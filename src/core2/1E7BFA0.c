#include "core2/1E7BFA0.h"

typedef struct { s32 unk0; u8 pad4[4]; f32 unk8; } Struct_1E7BFA0_124;
#define BFA0_124(self) (*(Struct_1E7BFA0_124 **)((u8 *)(self) + 0x124))
void _fxstep_freeState(s32);

extern f32 D_80119340[][3];
extern f32 D_80119430[][2];
extern f32 D_801194D0[];

s32 func_800A26B0() 
{
    return 0xC;
}

extern s32 D_80119320[];

void player_spawnSurfaceSplash(PlayerState *arg0) {
    f32 position[3];
    f32 water;
    f32 sp2C;
    f32 sp28;

    player_getCoords(arg0, position);
    water = player_getWaterHeight(arg0);
    player_getBodySize(arg0, &sp2C, &sp28);
    if (!(sp2C + sp28 < water - position[1])) {
        position[1] = water;
        player_spawnWaterRipple(arg0, 1);
        func_800BABB8(_fxsplash_spawn(position, 25.0f), NULL, NULL, 1.0f, D_80119320);
    }
}

typedef struct { u8 pad0[4]; u8 unk4; } Struct_1E7BFA0_124_275C;

void player_spawnWaterSplash(PlayerState *self, s32 arg1) {
    f32 pos[3];
    f32 speed;
    s32 splash;

    player_spawnWaterRipple(self, 2);
    speed = ml_map_f(baphysics_get_horizontal_velocity(self), 0.0f, 500.0f, 70.0f, 250.0f);
    activePlayer_getBodyPointPosition((*(Struct_1E7BFA0_124_275C **)((u8 *)(self) + 0x124))->unk4, pos);
    if (arg1 == 0) {
        pos[1] = player_getWaterHeight(self);
    }
    splash = _fxsplash_spawn(pos, 8.0f);
    particleEmitter_setVelocityRange((unkStruct800BA198 *)splash, -speed, 300, -speed, speed, 350, speed);
    particleEmitter_emitN(splash, 5);
}

f32 _basnowball_getHealthRatio(PlayerState *);
s32 _bsvan_spawnParticles(PlayerState *);
s32 _bswasher_playLandingEffect(PlayerState *);
void _fxstep_playLandingSound(s32, s32);
void _fxstep_playConfiguredSurfaceSound(s32, s32);
s32 bs_hasCurrentStateFlags(PlayerState *, s32);

void player_playTransformationStepEffect(s32 arg0, s32 arg1, s32 playerIndex) {
    s32 pad;
    s32 inWater;
    s32 isSplash;
    PlayerState *self;

    self = character_getPlayerState(playerIndex);
    isSplash = arg1 == 4 || arg1 == 0xB || (arg1 == 0x15) != 0;
    inWater = player_inWater(self);
    if (isSplash) {
        player_spawnWaterSplash(self, arg1 == 0x15);
    }
    switch (activePlayer_getTransformation()) {
        case TRANSFORM_F_DETONATOR:
            if (isSplash || inWater) {
                _fxstep_playConfiguredSurfaceSound(arg0, 0xE);
            } else {
                basfx_playWorldSound(self, 0x448, 1.0f, 5000);
            }
            break;
        case TRANSFORM_E_GOLDENGOLIATH:
            _bashake_playAtPlayer(self, 0, 0);
            _fxstep_playConfiguredSurfaceSound(arg0, 0x13);
            if (arg1 == 0x14) {
                _fxstep_playConfiguredSurfaceSound(arg0, 0x14);
            }
            break;
        case TRANSFORM_13_TREXLARGE:
            _bashake_playAtPlayer(self, 0, 0);
            _fxstep_playConfiguredSurfaceSound(arg0, 0x16);
            break;
        case TRANSFORM_1_BK:
        case TRANSFORM_B_KAZOOIE:
            if (bs_hasCurrentStateFlags(self, 0x80)) {
                switch (_bashoes_getType(self)) {
                    case 4:
                        _fxstep_playConfiguredSurfaceSound(arg0, 0x17);
                        break;
                    case 5:
                        _fxstep_playConfiguredSurfaceSound(arg0, 0x1A);
                        break;
                }
            }
            break;
    }
}

void player_playLandingEffect(s32 arg0, s32 arg1, s32 playerIndex) {
    s32 pad[2];
    f32 size;
    s32 pad2[2];
    f32 pitch;
    PlayerState *self;
    s32 isSplash;

    self = character_getPlayerState(playerIndex);
    isSplash = arg1 == 4 || arg1 == 0xB || player_inWater(self);
    if (isSplash) {
        player_spawnSurfaceSplash(self);
    }
    switch (activePlayer_getTransformation()) {
        case TRANSFORM_2_SNOWBALL:
            size = _basnowball_getHealthRatio(self);
            _basnowball_spawnLandingEffects(self);
            pitch = ml_map_f(size, 0.0f, 1.0f, 1.5f, 0.85f);
            basfx_playWorldSound(self, 0x56E, pitch, ml_map_f(size, 0.0f, 1.0f, 8000.0f, 32767.0f));
            if (size == 1.0f) {
                _bashake_playAtPlayer(self, 1, 2);
            }
            break;
        case TRANSFORM_E_GOLDENGOLIATH:
            _fxstep_playLandingSound(arg0, 0x13);
            if (arg1 == 0x14) {
                _fxstep_playConfiguredSurfaceSound(arg0, 0x14);
            }
            _bashake_playAtPlayer(self, 3, 3);
            break;
        case TRANSFORM_13_TREXLARGE:
            _fxstep_playLandingSound(arg0, 0x16);
            _bashake_playAtPlayer(self, 3, 3);
            break;
        case TRANSFORM_12_TREXSMALL:
            _bashake_playAtPlayer(self, 1, 2);
            break;
        case TRANSFORM_10_VAN:
            basfx_playWorldSoundDefaultVolume(self, 0x4C7, 1.3f);
            _bashake_playAtPlayer(self, 1, 2);
            _bsvan_spawnParticles(self);
            break;
        case TRANSFORM_7_WASHINGMACHINE:
            basfx_playWorldSoundRandomDefaultVolume(self, 0x4C1, 0.9f, 0.92f);
            _bashake_playAtPlayer(self, 1, 2);
            _bswasher_playLandingEffect(self);
            break;
        case TRANSFORM_1_BK:
        case TRANSFORM_B_KAZOOIE:
            if (bs_hasCurrentStateFlags(self, 0x80)) {
                switch (_bashoes_getType(self)) {
                    case 4:
                        _fxstep_playLandingSound(arg0, 0x17);
                        break;
                    case 5:
                        _fxstep_playLandingSound(arg0, 0x1A);
                        break;
                }
            }
            break;
    }
}

void _fxstep_setSurface(s32, s32, f32);
void _fxstep_setPosition(s32, f32 *);

void player_setStepFxSurface(PlayerState *arg0) {
    f32 position[3];
    f32 height;
    s32 floor;

    player_getCoords(arg0, position);
    _fxstep_setPosition(**(s32 **)((u8 *)arg0 + 0x124), position);
    floor = player_getFloorProperties(arg0);
    _fxstep_setSurface(**(s32 **)((u8 *)arg0 + 0x124), floor, player_getWaterHeight(arg0));
}

void player_playStepAtAnimTime(PlayerState *arg0, f32 arg1, s32 arg2) {
    if (anctrl_isAt(baanim_getAnimCtrlPtr(arg0), arg1) != 0) {
        player_playFootstep(arg0, arg2);
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_setStepFxTypeAtTime(PlayerState *arg0, f32 arg1, s32 arg2) {
    if (anctrl_isAt(baanim_getAnimCtrlPtr(arg0), arg1) != 0) {
        player_setStepFxType(arg0, arg2);
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_freeStepEffects(PlayerState *self) {
    _fxstep_freeState(BFA0_124(self)->unk0);
}

void player_initStepFx(PlayerState *arg0) {
    *(*(s32 **)((s8 *)(arg0) + 0x124)) = _fxstep_init();
    func_800A2EDC(arg0, 1.0f);
    _fxstep_setEnabled(*(*(s32 **)((s8 *)(arg0) + 0x124)), game_isMultiplayer() == 0);
    _fxstep_setLandingCallback(*(*(s32 **)((s8 *)(arg0) + 0x124)), (s32 *) player_playLandingEffect, arg0->unk184);
    _fxstep_setPairCallback(*(*(s32 **)((s8 *)(arg0) + 0x124)), (s32 *) player_playTransformationStepEffect, arg0->unk184);
}

void _fxstep_updateConfiguredSingle(void *, f32, void *);

typedef struct {
    s32 unk0;
    u8 pad4[0x4];
    s32 unk8;
} Struct_1E7BFA0_temp_v0;

void player_updateStepFx(PlayerState *arg0) {
    enum bs_state_e sp24;
    Struct_1E7BFA0_temp_v0 *temp_v0;
    Struct_1E7BFA0_temp_v0 *temp_v0_2;

    sp24 = bs_getCurrentState(arg0);
    player_setStepFxSurface(arg0);
    if ((bs_getStateType(arg0, sp24) == 8) || (bs_hasStateFlags(arg0, sp24, 0x40) != 0)) {
        temp_v0 = (*(void **)((s8 *)(arg0) + 0x124));
        _fxstep_updateConfiguredSingle(temp_v0->unk0, 0.2f, temp_v0->unk8);
        return;
    }
    temp_v0_2 = (*(void **)((s8 *)(arg0) + 0x124));
    _fxstep_updateConfiguredSingle(temp_v0_2->unk0, 0, temp_v0_2->unk8);
}


void player_resetStepFx(PlayerState *arg0) {
    player_setStepFxSurface(arg0);
    _fxstep_updateSilentSingle(*(*(s32 **)((s8 *)(arg0) + 0x124)));
}

void func_800A2EDC(PlayerState *self, f32 arg1) {
    BFA0_124(self)->unk8 = arg1;
}

void _fxstep_updateConfiguredPair(void *, f32, void *);

void player_playFootstep(PlayerState *arg0, s32 arg1) {
    enum bs_state_e sp24;
    Struct_1E7BFA0_temp_v0 *temp_v0;
    Struct_1E7BFA0_temp_v0 *temp_v0_2;

    sp24 = bs_getCurrentState(arg0);
    player_setStepFxSurface(arg0);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x124))) + 4)) = (s8) arg1;
    if ((bs_getStateType(arg0, sp24) == 8) || (bs_hasStateFlags(arg0, sp24, 0x40) != 0)) {
        temp_v0 = (*(void **)((s8 *)(arg0) + 0x124));
        _fxstep_updateConfiguredPair(temp_v0->unk0, 0.2f, temp_v0->unk8);
        return;
    }
    temp_v0_2 = (*(void **)((s8 *)(arg0) + 0x124));
    _fxstep_updateConfiguredPair(temp_v0_2->unk0, 0, temp_v0_2->unk8);
}


void func_800A2F90(PlayerState *arg0, s32 arg1) {
    _fxstep_setPairIndex(*(*(s32 **)((s8 *)(arg0) + 0x124)), 0);
    player_playFootstep(arg0, arg1);
}


void player_setStepFxType(PlayerState *arg0, s32 arg1) {
    player_setStepFxSurface(arg0);
    (*(s8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x124))) + 4)) = (s8) arg1;
    _fxstep_updateSilentPair((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x124))) + 0)));
}


void player_defragStepFx(PlayerState *arg0) {
    *(*(s32 **)((s8 *)(arg0) + 0x124)) = particleEmitter_defrag(*(*(s32 **)((s8 *)(arg0) + 0x124)));
}

s32 func_800A3040() 
{
    return sizeof(ba_unkA0_s);
}

f32 player_getSpeedModifier(PlayerState* self)
{
    if (!cheat_isActive(CHEAT_7_SUPERBANJO))
    {
        return 1.0f;
    }
    if (player_wearingClawClambers(self) != 0)
    {
        return 1.2f;
    }
    return D_801194D0[self->unkA0->transformation];
}

void player_getBoundingBox(PlayerState* self, f32* arg1, f32* arg2)
{
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 temp_f0;

    player_getCylinderSize(self, &sp24, &sp20, &sp1C);
    temp_f0 = sp1C * 0.5f;
    ml_vec3f_assign_value(arg1, -sp24, sp20 - temp_f0, -sp24);
    ml_vec3f_assign_value(arg2, sp24, sp20 + temp_f0, sp24);
}

void player_getCylinderSize(PlayerState* self, f32* arg1, f32* arg2, f32* arg3)
{
    f32 temp_f0;
    u8 temp_v1;

    temp_v1 = self->unkA0->transformation;
    *arg1 = D_80119340[temp_v1][0];
    *arg2 = D_80119340[temp_v1][1];
    *arg3 = D_80119340[temp_v1][2];
    switch (temp_v1)
    {
    case 2:
        temp_f0 = _basnowball_getSize(self);
        *arg1 *= temp_f0;
        *arg2 *= temp_f0;
        *arg3 *= temp_f0;
        return;
    case 9:
        _bsfirstp_getCylinderSize();
        return;
    }
}

void player_getSphereSize(PlayerState* self, f32* arg1, f32* arg2)
{
    f32 temp_f0;
    u8 temp_v0;

    temp_v0 = self->unkA0->transformation;
    *arg1 = D_80119430[temp_v0][0];
    *arg2 = D_80119430[temp_v0][1];
    if (temp_v0 == 2)
    {
        temp_f0 = _basnowball_getSize(self);
        *arg1 *= temp_f0;
        *arg2 *= temp_f0;
    }
}

TransformationId player_getTransformation(PlayerState* self)
{
    return (TransformationId)self->unkA0->transformation;
}

s32 player_getFirstPersonType(PlayerState* self)
{
    return self->unkA0->unk2A;
}

f32 func_800A328C(PlayerState* self)
{
    return self->unkA0->unk48;
}

f32 player_getPeakHeightAboveWater(PlayerState* self)
{
    return self->unkA0->unk48 - player_getWaterHeight(self);
}

void func_800A32C4(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unk0); }

s32 func_800A32EC(PlayerState* self)
{
    return self->unkA0->unk2B;
}

ActorMarker* player_getJigsawDanceMarker(PlayerState* self)
{
    return self->unkA0->unk44;
}

s32 bs_isBKTogether(PlayerState* self)
{
    return bs_getSplitStatus() == SPLIT_STATE_NOTSPLIT;
}

void player_getLastStablePosition(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(arg1, self->unkA0->unk2C);
}

u8 func_800A3354(PlayerState* self)
{
    return self->unkA0->unk54;
}

u8 func_800A3360(PlayerState* self)
{
    return self->unkA0->unk55;
}

u8 func_800A336C(PlayerState* self)
{
    return self->unkA0->unk3C;
}

f32 bs_get_slope_tolerance(PlayerState* self)
{
    return self->unkA0->unk38 * 1;
}

f32 player_getLongLegDuration(PlayerState* self)
{
    return self->unkA0->unk24;
}

void func_800A33A0(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unkC); }

void func_800A33CC(PlayerState* self, f32* arg1) { ml_vec3f_copy(arg1, self->unkA0->unk18); }

u8 func_800A33F8(PlayerState* self)
{
    return self->unkA0->unk28;
}

u8 player_isFirstPersonActive(PlayerState* self)
{
    return self->unkA0->unk3F;
}

void player_setTransformation(PlayerState* self, TransformationId nextTransform)
{
    ba_unkA0_s* var_v0;

    var_v0 = self->unkA0;
    if (var_v0->transformation == TRANSFORM_A_BANJO)
    {
        player_setFlag(self, 1, 0);
        player_setPartVisibilityOverride(self, 0);
        var_v0 = self->unkA0;
    }
    var_v0->transformation = nextTransform;
    if (self->unkA0->transformation == TRANSFORM_A_BANJO)
    {
        player_setFlag(self, 1, 1);
        player_setPartVisibilityOverride(self, 1);
    }
}

void player_setFirstPersonType(PlayerState* self, s32 arg1)
{
    self->unkA0->unk2A = arg1;
}

void func_800A34AC(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unk0, arg1);
}

void func_800A34CC(PlayerState* self, s32 arg1)
{
    self->unkA0->unk2B = arg1;
}

void player_setJigsawDanceMarker(PlayerState* self, s32 arg1)
{
    self->unkA0->unk44 = arg1;
}

void func_800A34E4(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3C = arg1;
}

void func_800A34F0(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unkC, arg1);
}

void func_800A3514(PlayerState* self, f32* arg1)
{
    ml_vec3f_copy(self->unkA0->unk18, arg1);
}

void player_setRequestedTransformation(PlayerState* self, s32 arg1)
{
    self->unkA0->unk28 = arg1;
}

void player_setFirstPersonActive(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3F = arg1;
}

void func_800A3550(PlayerState* self, s32 arg1)
{
    self->unkA0->unk50 = arg1;
}

void func_800A355C(PlayerState* self)
{
    f32 sp24;
    s32 sp20;
    ba_unkA0_s* temp_v0;

    sp24 = player_getCoordVertical(self);
    sp20 = player_getMoveCategory(self);
    if ((player_isStable(self) != 0) || (player_inWater(self) != 0) || ((sp20 == 0xA) && (player_getActionForTarget(self, 0) != 3)) || (sp20 == 5))
    {
        func_800A3550(self, 1);
    }
    else
    {
        func_800A3550(self, 2);
    }
    temp_v0 = self->unkA0;
    if ((temp_v0->unk50 != 2) || !(sp24 <= temp_v0->unk4C))
    {
        temp_v0->unk48 = temp_v0->unk4C;
        self->unkA0->unk4C = sp24;
    }
}

void player_updateSlopeSlide(PlayerState* self)
{
    f32 sp3C;
    f32 slopeAngle;
    f32 sp34;
    s32 sp30;
    s32 sp2C;

    sp34 = time_getDelta();
	slopeAngle = player_getSlopeAngle(self);
    sp30 = player_getFloorProperties(self);
    if (self->unkA0->unk3D != 0)
    {
        self->unkA0->unk38 = slopeAngle > 35.0f ? 1.0f : 0.0f;
    }
    else
    {
        sp3C = ml_map_f(slopeAngle, 20.0f, 60.0f, 0.6f, 1.3f);
        if ((player_isTouchingFloor(self) == 0) && !(sp30 & 0x50))
        {
            sp2C = player_getWallFlags(self);
            if ((player_touchingWall(self) != 0) && (sp2C & 0x50))
            {
                sp30 = sp2C;
            }
        }
        if ((sp30 & 0x50) && (player_inWater(self) == 0))
        {
            self->unkA0->unk38 = ml_min_f(self->unkA0->unk38 + (sp34 * sp3C), 1.0f);
        }
        else
        {
            self->unkA0->unk38 = 0.0f;
        }
        if (self->unkA0->unk38 == 1.0f)
        {
            if (sp30 & 0x10)
            {
                bastatetimer_set(self, BA_STATE_TIMER_ID_5_SLIDE_TIMER, 0.18f);
            }
            else if (sp30 & 0x40)
            {
                bastatetimer_set(self, BA_STATE_TIMER_ID_6_TROT_SLIDE_TIMER, 0.18f);
            }
        }
    }
    self->unkA0->unk3D = 0;
}

void player_primeSlopeSlide(PlayerState* self)
{
    self->unkA0->unk38 = 0.98f;
}

void player_initState(PlayerState* self)
{
    f32 temp_f0;

    ml_vec3f_clear(self->unkA0->unk0);
    ml_vec3f_clear(self->unkA0->unkC);
    player_getCoords(self, self->unkA0->unk2C);
    self->unkA0->unk3D = 0;
    self->unkA0->unk38 = 0.0f;
    player_primeSlopeSlide(self);
    self->unkA0->unk3C = 1;
    self->unkA0->unk40 = 0.0f;
    self->unkA0->unk50 = 0;
    temp_f0 = player_getCoordVertical(self);
    self->unkA0->unk48 = temp_f0;
    self->unkA0->unk4C = temp_f0;
    self->unkA0->transformation = 0;
    player_setTransformation(self, bs_getStoredTransformation());
    self->unkA0->unk54 = 1;
    self->unkA0->unk55 = 1;
    self->unkA0->unk3E = 1;
}

void func_800A38F0(PlayerState* self, s32 arg1, s32 arg2)
{
    self->unkA0->unk54 = (u8)arg1;
    self->unkA0->unk55 = (u8)arg2;
}

void func_800A3904(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3E = (u8)arg1;
}

void func_800A3910(PlayerState* self, s32 arg1)
{
    self->unkA0->unk3D = arg1;
}

void player_setLongLegDuration(PlayerState* self, f32 arg1)
{
    self->unkA0->unk24 = arg1;
}

s32 player_startDialogAtPosition(PlayerState* self, s32 arg1)
{
    f32 sp2C[3];

    player_getCoords(self, sp2C);
    return func_800C05B8(arg1, 2, sp2C, NULL, 0, 0, 0);
}

s32 player_startCooldownDialog(PlayerState* self, s32 arg1)
{
    if (self->unkA0->unk40 != 0.0f)
    {
        return 0;
    }
    self->unkA0->unk40 = 10.0f;
    if (player_getTransformation(self) == TRANSFORM_11_CLOCKWORK)
    {
        bs_checkInterrupt(self, 0x1F);
    }
    if (arg1 != 0)
    {
        return player_startDialogAtPosition(self, arg1);
    }
    switch (player_getTransformation(self))
    {
    case TRANSFORM_A_BANJO:
        return player_startDialogAtPosition(self, 0x1212);
    case TRANSFORM_B_KAZOOIE:
        return player_startDialogAtPosition(self, 0x1213);
    case TRANSFORM_D_MUMBO:
        return player_startDialogAtPosition(self, 0x1214);
    case TRANSFORM_11_CLOCKWORK:
        return player_startDialogAtPosition(self, 0x1216);
    default:
        return player_startDialogAtPosition(self, 0x1217);
    }
}

void player_updateMovementEnvironment(PlayerState* self)
{
    ba_unkA0_s* temp_v0;

    temp_v0 = self->unkA0;
    if (temp_v0->unk40 != 0.0f)
    {
        timer_reachedZero(&temp_v0->unk40);
    }
    if (player_isStable(self) != 0)
    {
        player_getCoords(self, self->unkA0->unk2C);
    }
    if ((player_isStable(self) != 0) || (bs_matchesCurrentStateType(self, BS_STATETYPE_A_CLIMB) != 0))
    {
        baflag_clear(self, BA_FLAG_5_HAS_PECKED);
        baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
    }
    if (player_inWater(self) != 0)
    {
        baflag_clear(self, BA_FLAG_5_HAS_PECKED);
        baflag_clear(self, BA_FLAG_12_HAS_FLAPPED);
    }
    player_updateSlopeSlide(self);
    func_800A355C(self);
    if (player_isOnSurfaceType(self, 0x600) != 0)
    {
        baphysics_setFrameSpeedScale(self, 0.75f);
    }
}