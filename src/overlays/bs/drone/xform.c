#include "bs/drone/xform.h"

typedef struct {
    /* 0x00 */ s32 emitter[2];
    /* 0x08 */ f32 phase;
    /* 0x0C */ f32 phaseSpeed;
    /* 0x10 */ f32 emitTimer;
    /* 0x14 */ f32 particleScale;
    /* 0x18 */ f32 radius;
    /* 0x1C */ u8 emitting;
    /* 0x20 */ f32 wobbleTime;
    /* 0x24 */ f32 wobbleScale;
    /* 0x28 */ f32 wobbleAmount;
    /* 0x2C */ f32 startY;
    /* 0x30 */ u8 nextTransformation;
    /* 0x31 */ u8 transformation;
    /* 0x32 */ u8 state;
} DroneXform;

typedef struct {
    /* 0x000 */ u8 pad0[0x18C];
    /* 0x18C */ DroneXform *xform;
} XformPlayer;

extern s32 _bsdronexform_updateWobble;

XformPlayer *character_getPlayerState(s32);
f32 *camera_getPlayerPosition(XformPlayer *);
f32 _batimer_get(XformPlayer *, s32);
f32 func_800138D0(f32);
f32 func_80013970(f32);
f32 ml_sinWave_f(f32, f32);
f32 ml_cos2f();
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_quotient_fractional_f(f32, f32);
f32 ml_remainder_f(f32, f32);
f32 ml_sin2f(f32);
f32 player_getCoordVertical(XformPlayer *);
f32 time_getDelta(void);
s32 _badata_entrypoint_34(XformPlayer *);
s32 _batimer_decrement(XformPlayer *, s32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 func_800E1610(s32, f32, f32, f32 *);
s32 player_getTransformation(XformPlayer *);
u8 func_800A33F8(XformPlayer *);
void _badata_getTransformAnim(XformPlayer *, s32 *, f32 *);
void _badata_getTransformDroneAnim(XformPlayer *, s32 *, f32 *);
void _badronemem_init(XformPlayer *, s32);
void _badronemem_free(XformPlayer *);
void _batimer_set(XformPlayer *, s32, f32);
void activePlayer_getCoords(f32 *);
void baanim_playForDuration_loopSmooth(XformPlayer *, s32, f32);
void baflag_clear(XformPlayer *, s32);
void baflag_set(XformPlayer *, s32);
void baphysics_set_type(XformPlayer *, s32);
void bapitch_setIdeal(XformPlayer *, f32);
void baroll_setIdeal(XformPlayer *, f32);
void bs_setState(XformPlayer *, s32);
void baanim_setCallback(XformPlayer *, s32 *);
void player_updateTransformationModel(XformPlayer *);
void player_setCollisionMode(XformPlayer *, s32);
void baphysics_set_target_velocity(XformPlayer *, f32 *);
void baphysics_set_velocity(XformPlayer *, f32 *);
void bs_clearControlInterrupt(XformPlayer *);
void basfx_play(XformPlayer *, s32, f32);
void basfx_playWithVolume(XformPlayer *, s32, f32, s32);
void player_setUpdateTypes(XformPlayer *, s32, s32, s32, s32);
void partEmitMgr_freeEmitter(s32);
void particleEmitter_setAsset(s32, s32);
void particleEmitter_setPosition(s32, f32 *);
void particleEmitter_setStartSizeRange(s32, f32, f32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void collisions_setColor(s32, s32, s32);
void camera_moveTowardPoint(f32 *, f32 *, f32);
void transformation_transferHealth(s32, s32);
void boneTransformList_setTranslation(s32, s32, f32 *);
void particleEmitter_emitN(s32, s32);
void player_getCoords(XformPlayer *, f32 *);
void player_setCoordVertical(XformPlayer *, f32);
void player_setTransformation(XformPlayer *, s32);

s32 D_808011F0_bsdronexform[11] = {
    0x0029001B, 0xFFCEFFCE, 0x00150066, 0x00CC0025, 0x00070007, 0x00270000, 0x012C0000, 0x012C002B,
    0x00A600A6, 0x00161000, 0x00000000,
};

s32 D_8080121C_bsdronexform[11] = {
    0x0110001D, 0x09BA0015, 0x00B300CC, 0x00180000, 0x00000C00, 0x0C000022, 0x03330333, 0x03330333,
    0x002B00CC, 0x00CC011A, 0x00000000,
};

s32 D_80801248_bsdronexform[11] = {
    0x0110001D, 0x09B80015, 0x001900CC, 0x00180000, 0x00000F00, 0x0F000022, 0x03000300, 0x03000300,
    0x002B00A6, 0x00A6011A, 0x00000000,
};

s32 D_80801274_bsdronexform[17] = {
    0x1110001D, 0x09E2002C, 0xFF6A000A, 0xFF6A0096, 0x00320096, 0x001BFFCE, 0xFFCE0015, 0x00000099,
    0x00220047, 0x00510007, 0x00070027, 0x0000012C, 0x0000012C, 0x002B0200, 0x02000016, 0x1000081A,
    0x00000000,
};

s32 D_808012B8_bsdronexform[6] = { 0x002CFED4, 0x0096FED4, 0x012C00C8, 0x012C001B, 0xFF6AFF6A, 0x051A0000 };
s32 D_808012D0_bsdronexform[8] = { 0x002CFF9C, 0x000AFF9C, 0x0064000F, 0x0064001B, 0xFD44FD44, 0x00040066, 0x00070003, 0x041A0000 };

s32 D_808012F0_bsdronexform[17] = {
    0x1110001D, 0x09E5002C, 0xFFCE003C, 0xFFCE0032, 0x00960032, 0x001BFFCE, 0xFFCE0015, 0x00000099,
    0x00220047, 0x00510007, 0x00070027, 0x0000012C, 0x0000012C, 0x002B0200, 0x02000016, 0x1000081A,
    0x00000000,
};

s32 D_80801334_bsdronexform[6] = { 0x002CFE70, 0x0096FE70, 0x019000C8, 0x0190001B, 0xFF38FF38, 0x051A0000 };

s32 D_8080134C_bsdronexform[9] = {
    0x002CFF38, 0x000AFF38, 0x00C80014, 0x00C8001B, 0xFCAEFCAE, 0x00040066, 0x00070003, 0x041A0000,
    0x00000000,
};

void bsdronexform_configureEmitter(XformPlayer *self, s32 emitter, s32 assetId) {
    func_800BABB8(emitter, NULL, NULL, 1.0f, D_808011F0_bsdronexform);
    particleEmitter_setAsset(emitter, assetId);
}

void bsdronexform_setEmitterVelocity(XformPlayer *self, s32 emitter, f32 x, f32 z) {
    particleEmitter_setVelocityRange(emitter, x * 30.0f, 10, z * 30.0f, x * 30.0f, 10, z * 30.0f);
    particleEmitter_setStartSizeRange(emitter, self->xform->particleScale, self->xform->particleScale);
}

void bsdronexform_emitOrbitParticles(XformPlayer *self) {
    f32 angle;
    f32 turn;
    f32 cosine;
    f32 sine;
    f32 phase;
    f32 position[3];

    activePlayer_getCoords(position);
    phase = self->xform->phase;
    turn = ml_quotient_fractional_f(phase, 0.38f);
    sine = ml_sin2f(360.0f * turn);
    cosine = ml_cos2f();
    position[0] += sine * self->xform->radius;
    position[1] += ml_mapNormal_f(ml_quotient_fractional_f(phase, 1.14f), 0.0f, 130.0f);
    position[2] += cosine * self->xform->radius;
    bsdronexform_setEmitterVelocity(self, self->xform->emitter[1], sine, cosine);
    particleEmitter_setPosition(self->xform->emitter[1], position);
    particleEmitter_emitN(self->xform->emitter[1], 1);

    activePlayer_getCoords(position);
    angle = (1.0f - ml_remainder_f(turn + 0.5f, 1.0f)) * 360.0f;
    position[0] -= func_80013970(angle) * self->xform->radius;
    position[1] += ml_mapNormal_f(ml_quotient_fractional_f(phase, 1.14f), 130.0f, 0.0f);
    position[2] -= func_800138D0(angle) * self->xform->radius;
    bsdronexform_setEmitterVelocity(self, self->xform->emitter[0], sine, cosine);
    particleEmitter_setPosition(self->xform->emitter[0], position);
    particleEmitter_emitN(self->xform->emitter[0], 1);
}

void bsdronexform_freeEmitters(XformPlayer *self) {
    partEmitMgr_freeEmitter(self->xform->emitter[1]);
    partEmitMgr_freeEmitter(self->xform->emitter[0]);
}

void bsdronexform_initEmitters(XformPlayer *self) {
    self->xform->emitter[0] = func_800B53A4(0x32);
    bsdronexform_configureEmitter(self, self->xform->emitter[0], 0x6F7);
    self->xform->emitter[1] = func_800B53A4(0x32);
    bsdronexform_configureEmitter(self, self->xform->emitter[1], 0x6F8);
    self->xform->emitTimer = 0.0f;
    self->xform->phase = 0.0f;
    self->xform->phaseSpeed = 1.0f;
    self->xform->radius = 55.0f;
    self->xform->particleScale = 0.35f;
    self->xform->emitting = FALSE;
}

void bsdronexform_setPhaseSpeed(XformPlayer *self, f32 phaseSpeed) {
    self->xform->phaseSpeed = phaseSpeed;
}

void bsdronexform_setRadius(XformPlayer *self, f32 radius) {
    self->xform->radius = radius;
}

void bsdronexform_setParticleScale(XformPlayer *self, f32 particleScale) {
    self->xform->particleScale = particleScale;
}

void bsdronexform_spawnBurst(XformPlayer *self, f32 *position) {
    s32 emitter;

    func_800BABB8(0, position, NULL, 1.0f, D_8080121C_bsdronexform);
    func_800BABB8(0, position, NULL, 1.0f, D_80801248_bsdronexform);
    emitter = func_800BABB8(0, position, NULL, 1.0f, D_80801274_bsdronexform);
    emitter = func_800BABB8(emitter, position, NULL, 1.0f, D_808012B8_bsdronexform);
    func_800BABB8(emitter, position, NULL, 1.0f, D_808012D0_bsdronexform);
    emitter = func_800BABB8(0, position, NULL, 1.0f, D_808012F0_bsdronexform);
    emitter = func_800BABB8(emitter, position, NULL, 1.0f, D_80801334_bsdronexform);
    func_800BABB8(emitter, position, NULL, 1.0f, D_8080134C_bsdronexform);
}

void bsdronexform_updateEmitters(XformPlayer *self) {
    self->xform->emitTimer -= time_getDelta();
    while (self->xform->emitTimer < 0.0f) {
        bsdronexform_emitOrbitParticles(self);
        self->xform->phase += 0.017f * self->xform->phaseSpeed;
        self->xform->emitTimer += 0.017f;
    }
}

void bsdronexform_updateWobble(s32 arg0, s32 arg1) {
    f32 scale[3];
    XformPlayer *self;
    s32 i;

    self = character_getPlayerState(arg1);
    for (i = 0; i != 3; i++) {
        scale[i] = ml_sinWave_f(self->xform->wobbleTime + ((f32)i / 3.0f) * 0.5f, 0.5f) * (self->xform->wobbleScale * self->xform->wobbleAmount) + self->xform->wobbleScale;
    }
    boneTransformList_setTranslation(arg0, 3, scale);
}

void bsdronexform_clearAnimationCallback(s32 arg0) {
    baanim_setCallback((XformPlayer *)arg0, NULL);
}

void bsdronexform_initWobble(XformPlayer *self) {
    self->xform->wobbleTime = 0.0f;
    self->xform->wobbleScale = 1.0f;
    self->xform->wobbleAmount = 0.0f;
    baanim_setCallback(self, &_bsdronexform_updateWobble);
}

void bsdronexform_setWobbleAmount(XformPlayer *self, f32 wobbleAmount) {
    self->xform->wobbleAmount = wobbleAmount;
}

void bsdronexform_setWobbleScale(XformPlayer *self, f32 wobbleScale) {
    self->xform->wobbleScale = wobbleScale;
}

void bsdronexform_updateWobbleTime(XformPlayer *self) {
    self->xform->wobbleTime += time_getDelta();
}

void bsdronexform_setState(XformPlayer *self, s32 state) {
    s32 anim;
    f32 duration;
    f32 position[3];
    s32 transformation;

    self->xform->state = state;
    switch (state) {
        case 1:
            self->xform->emitting = TRUE;
            self->xform->startY = player_getCoordVertical(self);
            bsdronexform_setPhaseSpeed(self, 0.28f);
            bsdronexform_setRadius(self, 180.0f);
            bsdronexform_setParticleScale(self, 0.04f);
            bsdronexform_setWobbleAmount(self, 0.05f);
            baphysics_set_type(self, 7);
            _batimer_set(self, 0, 2.8f);
            basfx_playWithVolume(self, 0x5D2, 1.0f, 20000);
            break;
        case 2:
            _batimer_set(self, 0, 0.5f);
            baphysics_set_type(self, 0xB);
            break;
        case 3:
            _batimer_set(self, 0, 0.05f);
            break;
        case 4:
            _batimer_set(self, 0, 0.8f);
            break;
        case 5:
            player_getCoords(self, position);
            position[1] += 30.0f;
            camera_moveTowardPoint(camera_getPlayerPosition(self), position, 80.0f);
            bsdronexform_spawnBurst(self, position);
            _batimer_set(self, 0, 0.1f);
            break;
        case 6:
            player_getCoords(self, position);
            func_800E1610(2, 80.0f, 0.85f, position);
            basfx_play(self, 0x490, 1.0f);
            transformation_transferHealth(player_getTransformation(self), func_800A33F8(self));
            transformation = func_800A33F8(self);
            player_setTransformation(self, transformation);
            player_updateTransformationModel(self);
            _badata_getTransformDroneAnim(self, &anim, &duration);
            baanim_playForDuration_loopSmooth(self, anim, duration);
            _batimer_set(self, 0, 0.1f);
            break;
        case 7:
            _batimer_set(self, 0, 0.8f);
            break;
        case 8:
            _batimer_set(self, 0, 1.0f);
            break;
        case 9:
            self->xform->emitting = FALSE;
            _batimer_set(self, 0, 0.7f);
            baphysics_set_type(self, 7);
            break;
    }
}

void bsdronexform_exit(XformPlayer *self) {
    player_setCollisionMode(self, 1);
    collisions_setColor(0xFF, 0xFF, 0xFF);
    bsdronexform_freeEmitters(self);
    bsdronexform_clearAnimationCallback((s32)self);
    bs_clearControlInterrupt(self);
    baflag_clear(self, 0x1B);
    _badronemem_free(self);
}

void bsdronexform_enter(XformPlayer *self) {
    f32 duration;
    s32 anim;

    _badronemem_init(self, sizeof(DroneXform));
    _badata_getTransformAnim(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    player_setUpdateTypes(self, 1, 1, 3, 7);
    baphysics_set_velocity(self, NULL);
    baphysics_set_target_velocity(self, NULL);
    bapitch_setIdeal(self, 0.0f);
    baroll_setIdeal(self, 0.0f);
    player_setCollisionMode(self, 6);
    bsdronexform_initEmitters(self);
    bsdronexform_initWobble(self);
    self->xform->transformation = player_getTransformation(self);
    self->xform->nextTransformation = func_800A33F8(self);
    baflag_set(self, 0x1B);
    self->xform->state = 0;
    bsdronexform_setState(self, 1);
}

f32 bsdronexform_mapTimer(XformPlayer *self, s32 timer, f32 duration, f32 from, f32 to) {
    return ml_map_f(_batimer_get(self, timer), duration, 0.0f, from, to);
}

void bsdronexform_update(XformPlayer *self) {
    s32 done;

    if (self->xform->emitting) {
        bsdronexform_updateEmitters(self);
    }
    bsdronexform_updateWobbleTime(self);
    switch (self->xform->state) {
        case 1:
            done = _batimer_decrement(self, 0);
            player_setCoordVertical(self, bsdronexform_mapTimer(self, 0, 2.8f, 0.0f, 90.0f) + self->xform->startY);
            bsdronexform_setPhaseSpeed(self, bsdronexform_mapTimer(self, 0, 2.8f, 0.28f, 1.0f));
            bsdronexform_setRadius(self, bsdronexform_mapTimer(self, 0, 2.8f, 180.0f, 55.0f));
            bsdronexform_setParticleScale(self, bsdronexform_mapTimer(self, 0, 2.8f, 0.04f, 0.35f));
            bsdronexform_setWobbleScale(self, bsdronexform_mapTimer(self, 0, 2.8f, 1.0f, 0.8f));
            bsdronexform_setWobbleAmount(self, bsdronexform_mapTimer(self, 0, 2.8f, 0.05f, 0.4f));
            collisions_setColor(bsdronexform_mapTimer(self, 0, 2.8f, 255.0f, 200.0f), bsdronexform_mapTimer(self, 0, 2.8f, 255.0f, 80.0f), bsdronexform_mapTimer(self, 0, 2.8f, 255.0f, 80.0f));
            if (done) {
                bsdronexform_setState(self, 2);
            }
            break;
        case 2:
            done = _batimer_decrement(self, 0);
            bsdronexform_setWobbleAmount(self, bsdronexform_mapTimer(self, 0, 0.5f, 0.4f, 0.6f));
            if (done) {
                bsdronexform_setState(self, 3);
            }
            break;
        case 3:
            done = _batimer_decrement(self, 0);
            bsdronexform_setWobbleScale(self, bsdronexform_mapTimer(self, 0, 0.05f, 0.8f, 1.2f));
            if (done) {
                bsdronexform_setState(self, 4);
            }
            break;
        case 4:
            done = _batimer_decrement(self, 0);
            bsdronexform_setWobbleScale(self, bsdronexform_mapTimer(self, 0, 0.8f, 1.2f, 0.09f));
            if (done) {
                bsdronexform_setState(self, 5);
            }
            break;
        case 5:
            if (_batimer_decrement(self, 0)) {
                bsdronexform_setState(self, 6);
            }
            break;
        case 6:
            if (_batimer_decrement(self, 0)) {
                bsdronexform_setState(self, 7);
            }
            break;
        case 7:
            done = _batimer_decrement(self, 0);
            bsdronexform_setWobbleScale(self, bsdronexform_mapTimer(self, 0, 0.8f, 0.09f, 1.0f));
            if (done) {
                bsdronexform_setState(self, 8);
            }
            break;
        case 8:
            bsdronexform_setParticleScale(self, bsdronexform_mapTimer(self, 0, 1.0f, 0.35f, 0.03f));
            bsdronexform_setWobbleAmount(self, bsdronexform_mapTimer(self, 0, 1.0f, 0.6f, 0.05f));
            collisions_setColor(bsdronexform_mapTimer(self, 0, 1.0f, 200.0f, 255.0f), bsdronexform_mapTimer(self, 0, 1.0f, 80.0f, 255.0f), bsdronexform_mapTimer(self, 0, 1.0f, 80.0f, 255.0f));
            if (_batimer_decrement(self, 0)) {
                bsdronexform_setState(self, 9);
            }
            break;
        case 9:
            done = _batimer_decrement(self, 0);
            player_setCoordVertical(self, bsdronexform_mapTimer(self, 0, 0.7f, 90.0f, 0.0f) + self->xform->startY);
            if (done) {
                bs_setState(self, _badata_entrypoint_34(self));
            }
            break;
    }
}
