#include "common.h"

// second view of the Actor: performs an action, then repeats it every few seconds
typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ f32 playerPosition[3];
    /* 0x24 */ s32 (*action)();
    /* 0x28 */ f32 timer;
    /* 0x2C */ f32 duration;
    /* 0x30 */ u8 state;
    /* 0x31 */ u8 pad31[0x1F];
    /* 0x50 */ int (*condition)(s32);
} Struct_chbanjoctrl;

ActorMarker *character_getFloorMarker(s32);
s32 character_getTransform(s32);
f32 ml_getYawBetween(f32 *, f32 *);
f32 func_8010CD28(Actor *);
f32 mlAbsF(f32);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
int character_isFlying(s32);
int character_isSwimmingDeep(s32);
int character_isStableOnFloor(s32);
int character_isUsingWonderwing(s32);
int ml_vec3f_is_not_zero(f32 *);
s32 _chbanjoctrl_checkWaterInterrupt(Actor *);
s32 _chbanjoctrl_checkTransformInterrupt(Actor *);
s32 _subaddieDll_updateActorSurface(Actor *);
s32 character_getActiveIndex(void);
s32 character_inBanSackState(s32);
s32 character_inBanShackState(s32);
s32 character_inClimbingState(s32);
s32 character_inStiltState(s32);
s32 character_includedInTransformMask(s32, s32);
s32 character_isStable(s32);
s32 main_getFrameCountBits(s32);
s32 collision_findFloorHeight(f32 *, f32, f32, s32, f32 *);
s32 gcbound_findPointInRegion(f32 *, s32, s32);
s32 character_pushOutOfSphere(s32, f32 *, f32, f32);
s32 character_getFloorSurfaceType(s32);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
s32 character_getShoeType(s32);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithPositionAndValue(s32, s32, f32 *, s32);
s32 func_800F7E3C(s32, s32);
s32 player_isCachedInCylinder(f32 *, s32, s32, s32);
s32 timer_reachedZero(f32 *);
void _chhotwaterpoolbits_spawnSplash(Actor *, f32);
void activePlayer_getCoords(f32 *);
void character_get_velocity_vec3f(s32, f32 *);
void func_800C4AF0(f32 *, void *);
void ml_getHorizontalOffsetByYaw(f32 *, f32, f32);
void character_getBounds(s32, f32 *, f32 *);
void character_playMotorSound(s32, f32, f32, f32);
void character_interruptWithPosition(s32, s32, f32 *);
void func_800F7814(s32, f32 *);
void character_setPendingCoords(s32, f32 *);
void func_800FC6B0(s32);
void comusic_stopTrackWhenSilent(s32);
void comusic_fadeTrack(s32, s32, s32);
void comusic_setThemeVolumeScale(f32);
void comusic_addSoundCategory(u32);
void func_800FECB8(u32);
void func_80101FDC(Actor *, u32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_clear(f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_set_length(f32 *, f32);

void chbanjoctrl_updateTimedInterrupt(Actor *);
void chbanjoctrl_init(Actor *);
void chbanjoctrl_initActions(Actor *);
void chbanjoctrl_free(Actor *);
void chbanjoctrl_update(Actor *);
void chbanjoctrl_checkLanding(Actor *);
s32 chbanjoctrl_isYawClear(f32);
f32 chbanjoctrl_findClearYaw(f32);
void chbanjoctrl_checkPlayerApproach(Actor *);
s32 chbanjoctrl_checkWaterInterrupt(Actor *);
void chbanjoctrl_playTransformSound(Actor *);
s32 chbanjoctrl_checkTransformInterrupt(Actor *);
void chbanjoctrl_setActionState(Struct_chbanjoctrl *, s32);
void chbanjoctrl_initActionTimer(Struct_chbanjoctrl *, f32, int (*)(s32), s32 (*)(Actor *));
int chbanjoctrl_isPlayerEligible(Struct_chbanjoctrl *);
void chbanjoctrl_updateActionTimer(Struct_chbanjoctrl *);
s32 chbanjoctrl_hasFloorCollision(Actor *);
void chbanjoctrl_checkPlayerVelocity(Actor *, s32);
void chbanjoctrl_offsetPosition(f32 *, f32, f32);
void chbanjoctrl_clampPlayerPosition(Actor *, s32);
void chbanjoctrl_updatePlayerPosition(Actor *);
void chbanjoctrl_launchPlayerOut(Actor *);
void chbanjoctrl_clampPlayerHeight(Actor *);
void chbanjoctrl_checkDistantGround(Actor *);
void chbanjoctrl_stopMusic(Actor *);
void chbanjoctrl_pushFlyingPlayer(Actor *);
void chbanjoctrl_updateHeightMusic(Actor *);
void func_808011F4_chbanjoctrl(Actor *);

void chbanjoctrl_update(Actor *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chbanjoctrl_free(Actor *actor);
void chbanjoctrl_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_80801270_chbanjoctrl = {
    /*0x0*/ 0xB2,
    /*0x2*/ 0x14D,
    /*0x4*/ 0,
    /*0x6*/ 14,
    /*0x8*/ NULL,
    /*0xC*/ chbanjoctrl_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chbanjoctrl_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbanjoctrl_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_808012B8_chbanjoctrl[3] = { 0.0f, 0.0f, 0.0f };
s16 D_808012C4_chbanjoctrl[8] = { 0x0013, 0x0593, 0x000D, 0x00F3, 0x010C, 0x0014, 0x0000, 0x0000 };
s16 D_808012D4_chbanjoctrl[8] = { 0x0013, 0x0510, 0x000D, 0x00F3, 0x010C, 0x0014, 0x0000, 0x0000 };
s16 D_808012E4_chbanjoctrl[8] = { 0x0013, 0x0494, 0x0018, 0x000D, 0x012E, 0x0138, 0x0014, 0x0000 };
f32 D_808012F4_chbanjoctrl[3] = { 0.0f, 0.0f, 0.0f };

ActorData* chbanjoctrl_getActorData()
{
    return &D_80801270_chbanjoctrl;
}
void chbanjoctrl_init(Actor *actor) {
    s32 state = actor->rotation[1];

    if (state == 3) {
        actor->position[0] = 0.0f;
        actor->position[2] = 0.0f;
        if (map_getCurrent() == 0x12B) {
            actor->unk64_20 = FALSE;
        } else {
            actor->unk64_20 = TRUE;
        }
    }
    func_80101FDC(actor, state);
    chbanjoctrl_initActions(actor);
}

void chbanjoctrl_initActions(Actor *actor) {
    actor->unk70_25 = 0;
    switch (actor->unk70_10) {
    case 2:
        _subaddieDll_updateActorSurface(actor);
        break;
    case 4:
        chbanjoctrl_initActionTimer((Struct_chbanjoctrl *)actor, 3.0f, character_isStableOnFloor, _chbanjoctrl_checkWaterInterrupt);
        break;
    case 5:
        chbanjoctrl_initActionTimer((Struct_chbanjoctrl *)actor, 3.0f, character_isSwimmingDeep, _chbanjoctrl_checkTransformInterrupt);
        break;
    }
}

void chbanjoctrl_free(Actor *actor) {
    if (actor->unk70_10 == 11) {
        func_808011F4_chbanjoctrl(actor);
    }
}

void chbanjoctrl_update(Actor *arg0) {
    if (func_80090128()) {
        activePlayer_getCoords(arg0->actorDataf);
        switch (arg0->unk70_10) {
        case 2:
            chbanjoctrl_checkLanding(arg0);
            break;
        case 3:
            chbanjoctrl_checkPlayerApproach(arg0);
            break;
        case 4:
        case 5:
            chbanjoctrl_updateActionTimer((Struct_chbanjoctrl *)arg0);
            break;
        case 6:
            chbanjoctrl_updatePlayerPosition(arg0);
            break;
        case 7:
            chbanjoctrl_launchPlayerOut(arg0);
            break;
        case 8:
            chbanjoctrl_clampPlayerHeight(arg0);
            break;
        case 9:
            chbanjoctrl_updateTimedInterrupt(arg0);
            break;
        case 10:
            chbanjoctrl_checkDistantGround(arg0);
            break;
        case 11:
            chbanjoctrl_updateHeightMusic(arg0);
            break;
        case 12:
            chbanjoctrl_pushFlyingPlayer(arg0);
            break;
        case 1:
            break;
        }
    }
}

void chbanjoctrl_checkLanding(Actor *actor) {
    if (chbanjoctrl_hasFloorCollision(actor) && (actor->actorDataf[1] < actor->position[1])) {
        activePlayer_checkInterrupt(0x91);
    }
}

s32 chbanjoctrl_isYawClear(f32 arg0) {
    s32 i;

    for (i = 0; i < 360; i += 90) {
        if (ml_absBalancedNormalizeAngle_diff_f(i, arg0) < 6.0f) {
            return FALSE;
        }
    }
    for (i = 45; i < 405; i += 90) {
        if (ml_absBalancedNormalizeAngle_diff_f(i, arg0) < 7.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

f32 chbanjoctrl_findClearYaw(f32 arg0) {
    f32 step = 1.0f;
    f32 angle;
    s32 done = FALSE;

    do {
        angle = arg0 + step;
        if (chbanjoctrl_isYawClear(angle)) {
            return angle;
        }
        angle = arg0 - step;
        if (chbanjoctrl_isYawClear(angle)) {
            return angle;
        }
        step += 2.0f;
    } while (!done);
    return arg0;
}

void chbanjoctrl_checkPlayerApproach(Actor *actor) {
    s32 index;
    f32 sp28[3];
    f32 yaw;

    if (actor->actorDataf[1] <= actor->position[1] && player_isCachedInCylinder(D_808012B8_chbanjoctrl, 0xC1C, -0x8C, -0xFA)) {
        index = character_getActiveIndex();
        if (character_isStable(index) && character_canReadInput(index)) {
            yaw = func_8010CD28(actor);
            yaw = chbanjoctrl_findClearYaw(yaw);
            ml_getHorizontalOffsetByYaw(sp28, yaw, 3100.0f);
            sp28[1] = 0.0f;
            if (character_checkInterruptWithPositionAndValue(character_getActiveIndex(), 0x52, sp28, 1) == 2) {
                if (actor->unk64_20) {
                    chbanjoctrl_playTransformSound(actor);
                } else {
                    _chhotwaterpoolbits_spawnSplash(actor, 1.0f);
                }
            }
        }
    }
}

s32 chbanjoctrl_checkWaterInterrupt(Actor *actor) {
    if (character_checkInterrupt(character_getActiveIndex(), 0x51) == 2) {
        _chhotwaterpoolbits_spawnSplash(actor, 1.0f);
        return 1;
    }
    return 0;
}

void chbanjoctrl_playTransformSound(Actor *actor) {
    switch (character_getTransform(character_getActiveIndex())) {
    case 11:
        func_800C4AF0(actor->position, D_808012C4_chbanjoctrl);
        break;
    case 13:
        func_800C4AF0(actor->position, D_808012D4_chbanjoctrl);
        break;
    default:
        func_800C4AF0(actor->position, D_808012E4_chbanjoctrl);
        break;
    }
    character_playMotorSound(character_getActiveIndex(), 1.0f, 0.5f, 0.4f);
}

s32 chbanjoctrl_checkTransformInterrupt(Actor *actor) {
    if (character_tryDamageInterrupt(character_getActiveIndex(), 0xD, 3) != 0) {
        chbanjoctrl_playTransformSound(actor);
        return 1;
    }
    return 0;
}

void chbanjoctrl_setActionState(Struct_chbanjoctrl *arg0, s32 arg1) {
    if (arg1 == 2 && arg0->action(arg0) != 0) {
        arg0->timer = arg0->duration;
    }
    arg0->state = arg1;
}

void chbanjoctrl_initActionTimer(Struct_chbanjoctrl *arg0, f32 duration, int (*condition)(s32), s32 (*action)(Actor *)) {
    arg0->action = action;
    arg0->condition = condition;
    arg0->state = 1;
    arg0->duration = duration;
    arg0->timer = 0.0f;
}

int chbanjoctrl_isPlayerEligible(Struct_chbanjoctrl *arg0) {
    s32 index = character_getActiveIndex();

    return !character_inBanSackState(index) && !character_inBanShackState(index)
        && !character_includedInTransformMask(index, 0x8000) && arg0->condition(index);
}

void chbanjoctrl_updateActionTimer(Struct_chbanjoctrl *arg0) {
    switch (arg0->state) {
    case 1:
        if (chbanjoctrl_isPlayerEligible(arg0)) {
            chbanjoctrl_setActionState(arg0, 2);
        }
        break;
    case 2:
        timer_reachedZero(&arg0->timer);
        if (arg0->timer == 0.0f) {
            if (chbanjoctrl_isPlayerEligible(arg0)) {
                chbanjoctrl_setActionState(arg0, 2);
            } else {
                chbanjoctrl_setActionState(arg0, 1);
            }
        }
        break;
    }
}

s32 chbanjoctrl_hasFloorCollision(Actor *actor) {
    u32 index = actor->unk70_25;

    if (index == 0) {
        return 1;
    }
    return gcbound_findPointInRegion(actor->actorDataf, index - 1, 0) != -1;
}

void chbanjoctrl_checkPlayerVelocity(Actor *actor, s32 index) {
    f32 velocity[3];

    character_get_velocity_vec3f(index, velocity);
    if (velocity[1] <= 0.0f && actor->actorDataf[1] <= actor->position[1] + 200.0f) {
        if (actor->actorDataf[1] <= actor->position[1]) {
            chbanjoctrl_checkLanding(actor);
        } else if (character_isFlying(index)) {
            character_checkInterrupt(character_getActiveIndex(), 0x18);
        }
    }
}

void chbanjoctrl_offsetPosition(f32 *arg0, f32 arg1, f32 arg2) {
    ml_vec3f_assign_value(arg0, arg0[0] + arg1, arg0[1], arg0[2] + arg2);
}

void chbanjoctrl_clampPlayerPosition(Actor *actor, s32 arg1) {
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    s32 sp38 = FALSE;
    f32 sp2C[3];

    ml_vec3f_clear(sp54);
    character_getBounds(character_getActiveIndex(), sp48, sp3C);
    sp48[0] += 1200.0f;
    sp3C[0] -= 1200.0f;
    sp3C[1] -= 1200.0f;
    sp48[2] += 1200.0f;
    sp3C[2] -= 1200.0f;
    if (sp3C[1] < actor->actorDataf[1]) {
        actor->actorDataf[1] = sp3C[1];
        sp38 = TRUE;
    }
    if (actor->actorDataf[0] < sp48[0]) {
        actor->actorDataf[0] = sp48[0];
        chbanjoctrl_offsetPosition(sp54, 1.0f, 0);
    } else if (actor->actorDataf[0] > sp3C[0]) {
        actor->actorDataf[0] = sp3C[0];
        chbanjoctrl_offsetPosition(sp54, -1.0f, 0);
    }
    if (actor->actorDataf[2] < sp48[2]) {
        actor->actorDataf[2] = sp48[2];
        chbanjoctrl_offsetPosition(sp54, 0, 1.0f);
    } else if (actor->actorDataf[2] > sp3C[2]) {
        actor->actorDataf[2] = sp3C[2];
        chbanjoctrl_offsetPosition(sp54, 0, -1.0f);
    }
    if (ml_vec3f_is_not_zero(sp54)) {
        sp38 = TRUE;
        if (character_isFlying(arg1)) {
            ml_vec3f_set_length(sp54, 100.0f);
            ml_getdiff_vec3f(sp2C, actor->actorDataf, sp54);
            character_interruptWithPosition(arg1, 0xA, sp2C);
        }
    }
    if (sp38) {
        character_setPendingCoords(arg1, actor->actorDataf);
    }
}

void chbanjoctrl_updatePlayerPosition(Actor *actor) {
    s32 index = character_getActiveIndex();

    chbanjoctrl_checkPlayerVelocity(actor, index);
    chbanjoctrl_clampPlayerPosition(actor, index);
}

void chbanjoctrl_launchPlayerOut(Actor *actor) {
    f32 radius = actor->unk74_7;
    s32 index = character_getActiveIndex();
    f32 sp3C[3];
    s32 pad;
    f32 dx;
    f32 dz;

    if (character_getTransform(index) == 1) {
        return;
    }
    if (actor->actorDataf[0] < actor->position[0] - radius || actor->position[0] + radius <= actor->actorDataf[0]
        || actor->actorDataf[1] < actor->position[1] - radius || actor->position[1] + radius - 100.0f <= actor->actorDataf[1]
        || actor->actorDataf[2] < actor->position[2] - radius || actor->position[2] + radius <= actor->actorDataf[2]) {
        return;
    }
    func_800F7E3C(index, 0);
    ml_vec3f_assign_value(sp3C, actor->actorDataf[0], actor->position[1] + radius, actor->actorDataf[2]);
    dx = actor->position[0] + radius - sp3C[0];
    if (radius < dx) {
        dx -= radius + radius;
    }
    dz = actor->position[2] + radius - sp3C[2];
    if (radius < dz) {
        dz -= radius + radius;
    }
    if (mlAbsF(dx) < mlAbsF(dz)) {
        sp3C[0] += dx;
    } else {
        sp3C[2] += dz;
    }
    func_800F7814(index, sp3C);
}

void chbanjoctrl_clampPlayerHeight(Actor *actor) {
    if (actor->position[1] < actor->actorDataf[1]) {
        actor->actorDataf[1] = actor->position[1];
        character_setPendingCoords(character_getActiveIndex(), actor->actorDataf);
    }
}

void chbanjoctrl_updateTimedInterrupt(Actor *arg0)
{
  if (((((timer_reachedZero_dupe(&arg0->unk58) != 0) && (character_getFloorSurfaceType(character_getActiveIndex()) == 0x19)) && (character_inBanSackState(character_getActiveIndex()) == 0)) && (character_isStable(character_getActiveIndex()) != 0)) && (character_checkInterrupt(character_getActiveIndex(), 0x51) == 2))
  {
    arg0->unk58 = 3.0f;
  }
}

void chbanjoctrl_checkDistantGround(Actor *actor) {
    s32 index;
    f32 sp58[3];
    f32 first;
    f32 last;
    f32 yaw;
    f32 dist;
    s32 i;

    if (!main_getFrameCountBits(4)) {
        return;
    }
    index = character_getActiveIndex();
    if (character_getShoeType(index) == 2) {
        return;
    }
    if (character_inClimbingState(index) || character_inStiltState(index)) {
        return;
    }
    if (character_inBanSackState(index) || character_inBanShackState(index)) {
        return;
    }
    if (character_getFloorSurfaceType(index) != 0x14 || character_isUsingWonderwing(index) || character_getFloorMarker(index)) {
        return;
    }
    if (!character_canReadInput(index) || !func_800F6438(index) || !character_isStable(index)) {
        return;
    }
    last = first = 0.0f;
    yaw = ml_getYawBetween(D_808012F4_chbanjoctrl, actor->actorDataf);
    for (i = 0; i < 600; i += 100) {
        dist = i + 3200.0f;
        ml_vec3f_getVecFromYaw(sp58, yaw, dist);
        sp58[1] = -3000.0f;
        if (collision_findFloorHeight(sp58, 100.0f, -100.0f, 0, &sp58[1]) && -3020.0f < sp58[1] && sp58[1] < -2980.0f) {
            last = dist;
            if (first == 0.0f) {
                first = dist;
            }
        }
    }
    ml_vec3f_getVecFromYaw(sp58, yaw, (first + last) * 0.5f);
    sp58[1] = -3000.0f;
    character_checkInterruptWithPositionAndValue(character_getActiveIndex(), 0x52, sp58, 1);
}

void chbanjoctrl_stopMusic(Actor *actor) {
    if (actor->unk64_20) {
        func_800FECB8(3);
        comusic_fadeTrack(0x4A, 0, 2000);
        comusic_stopTrackWhenSilent(0x4A);
        actor->unk64_20 = FALSE;
    }
}

void chbanjoctrl_pushFlyingPlayer(Actor *actor) {
    s32 index = character_getActiveIndex();

    if (character_isFlying(index)) {
        character_pushOutOfSphere(index, actor->position, 0.0f, actor->unk74_7);
    }
}

void chbanjoctrl_updateHeightMusic(Actor *actor) {
    f32 sp2C[3];
    f32 v;

    activePlayer_getCoords(sp2C);
    if (actor->position[1] < sp2C[1]) {
        if (!actor->unk64_20) {
            comusic_addSoundCategory(3);
            actor->unk64_20 = TRUE;
        }
        v = ml_map_f(sp2C[1] - actor->position[1], 0.0f, 2000.0f, 1.0f, 0.0f);
        comusic_setThemeVolumeScale(v);
        if (!comusic_isTrackQueued(0x4A)) {
            func_800FC6B0(0x4A);
        }
        comusic_fadeTrack(0x4A, (1.0f - v) * 20000.0f, 0x7D0);
    } else {
        chbanjoctrl_stopMusic(actor);
    }
}

void func_808011F4_chbanjoctrl(Actor *actor) {
    chbanjoctrl_stopMusic(actor);
}
