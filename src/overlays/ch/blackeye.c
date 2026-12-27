#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chblackeye_eventArg;

void *actor_getAdditionalMem(Actor *, u32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void collectable_collectItem(s32, s32);
s32 collectable_isCollected(s32, s32);
s32 flag_getAndSetValue(s32, s32);
s32 flag_getValue(s32);
void inventory_addValue(s32, s32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void soundEffect_play(s32);
f32 time_getDelta(void);
s32 activePlayer_canStartAction(s32, s32);
void activePlayer_pushOutOfBox(f32 *, f32 *);
void activePlayer_pushOutOfCylinder(f32 *, f32, f32, f32);
s32 func_800B53A4(s32);
void particleEmitter_setMinHeight(s32, s16);
void particleEmitter_setSpawnBoxRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_setStartSizeRange(s32, f32, f32);
void particleEmitter_setAlphaRange(s32, f32, f32);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void sfxsource_setSoundId(s32);
void refPoints_getPosition(s32, s32, f32 *);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
s32 actor_preDraw(Actor *);
s32 actor_findReachedAnimTime(Actor *, f32 *);
void func_80102424(Actor *, s32);
s32 player_isCachedWithinRange(f32 *, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _gcdialogcamera_setFocusPosition(f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddiedialog_isPlayerPressingButton(f32 *, s32, s32);
s32 _subaddiedialog_show(ActorMarker *, s32, s32, f32 *, s32);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_free(Actor *, u32);
void _suexpression_update(void *, ActorMarker *, u32);
void _suexpression_setGazeAngleLimits(void *, f32, f32);

void chblackeye_playSound(Actor *actor, s32 *arg1);
void chblackeye_updateSoundTimers(Actor *actor);
void chblackeye_startDialogue(Actor *actor, s32 arg1);
void chblackeye_updateBounds(Actor *actor);
void chblackeye_setPositionByState(Actor *actor, s32 state);
void chblackeye_spawnParticles(Actor *actor);
void chblackeye_spawnSoundParticles(Actor *actor);
void chblackeye_spawnImpact(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chblackeye_Anim;

void chblackeye_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chblackeye_free(Actor *actor);
void chblackeye_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chblackeye_eventHandler(Actor *actor, s32 event, Struct_chblackeye_eventArg arg2);

Struct_chblackeye_Anim D_80800DE0_chblackeye[4] = {
    { 0.0f, 0, 0 },
    { 17.5f, 0x151, 65 },
    { 9.0f, 0x152, 66 },
    { 5.8f, 0x153, 65 },
};

s32 D_80800E00_chblackeye[4] = { 0x00130541, 0x000D00F3, 0x010C0018, 0x00000000 };
s32 D_80800E10_chblackeye[4] = { 0x0013053D, 0x000D00F3, 0x010C0018, 0x00000000 };

s32 D_80800E20_chblackeye[12] = {
    0x00130545, 0x000D00F3, 0x010C0018, 0x00000000, 0x00130543, 0x000D00A6, 0x00C00018, 0x00000000,
    0x00130540, 0x00180000, 0x0013053E, 0x00180000,
};

s32 D_80800E50_chblackeye[4] = { 0x00130542, 0x000D00F3, 0x010C0016, 0x55F00000 };
s32 D_80800E60_chblackeye[2] = { 0x0013053F, 0x00180000 };
s32 D_80800E68_chblackeye[6] = { 0x0021000D, 0x00D900F3, 0x00191770, 0x1B580001, 0x006400FA, 0x00000000 };
s32 D_80800E80_chblackeye[8] = { 0x00130486, 0x000D00C0, 0x00D90015, 0x000C00CC, 0x00330019, 0x17701B58, 0x00010064, 0x00FA0000 };
s16 D_80800EA0_chblackeye[6] = { 0x0540, 0x042B, 0x0558, 0x0559, 0x0557, 0x0000 };
f32 D_80800EAC_chblackeye[3] = { -728.0f, 0.0f, -2621.0f };

s32 D_80800EB8_chblackeye[10] = {
    0x001D09DA, 0x0020FFFF, 0xFEB4001B, 0xFE0CFE0C, 0x00070001, 0x00150000, 0x00CC002B, 0x02000200,
    0x00161000, 0x041A0000,
};

s32 D_80800EE0_chblackeye[14] = {
    0x001D09DA, 0x0020FFFF, 0xFEB4002C, 0xFFA60096, 0xFFA6005A, 0x0190005A, 0x001BFAEC, 0xFAEC0007,
    0x00010015, 0x000000CC, 0x002B0200, 0x02000016, 0x10000A1A, 0x00000000,
};

s32 D_80800F18_chblackeye[21] = {
    0x001D06F4, 0x000B0032, 0x00320000, 0x0000002E, 0x000000D2, 0x028A0000, 0x01180320, 0x00260000,
    0x0000FF7E, 0x00000000, 0x00820021, 0x005A0000, 0x00000022, 0x00730099, 0x00730099, 0x00150000,
    0x00CC002B, 0x02000200, 0x003000CC, 0x00167000, 0x00000000,
};

s32 D_80800F6C_chblackeye[19] = {
    0x001D06F5, 0x000B0032, 0x00320000, 0x0000002E, 0x0000003C, 0x028A0000, 0x00960320, 0x00260000,
    0xFF7E0000, 0x00000082, 0x00000022, 0x00730099, 0x00730099, 0x00150000, 0x00CC002B, 0x02000200,
    0x003000CC, 0x00167000, 0x00000000,
};

f32 D_80800FB8_chblackeye[16] = {
    0.59f, 0.76f, 0.83f, 0.9f, -1.0f, 0.274f, 0.304f, 0.338f,
    0.377f, 0.397f, 0.42f, 0.465f, 0.504f, 0.65f, 0.67f, -1.0f,
};

f32 D_80800FF8_chblackeye[3] = { 0.43f, 0.53f, -1.0f };
f32 D_80801004_chblackeye[6] = { 0.46f, 0.56f, -1.0f, 0.4444f, 0.4905f, -1.0f };
f32 D_8080101C_chblackeye[2] = { 0.64f, -1.0f };
f32 D_80801024_chblackeye[2] = { 0.73f, -1.0f };
f32 D_8080102C_chblackeye[4] = { 825.0f, 30.0f, 200.0f, 500.0f };
f32 D_8080103C_chblackeye[4] = { 695.0f, 500.0f, 300.0f, 347.5f };

ActorData D_8080104C_chblackeye = {
    /*0x0*/ 0x2E2,
    /*0x2*/ 0x31D,
    /*0x4*/ 0x6D4,
    /*0x6*/ 1,
    /*0x8*/ D_80800DE0_chblackeye,
    /*0xC*/ chblackeye_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1D68,
    /*0x28*/ chblackeye_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chblackeye_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chblackeye_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chblackeye_playSound(Actor *actor, s32 *arg1) {
    if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        _subaddieaudioquick_playSound(actor, actor->position, arg1);
    }
}

void chblackeye_updateSoundTimers(Actor *actor) {
    f32 dt = time_getDelta();

    if (actor->actorDataf[3] > 0.0f) {
        actor->actorDataf[3] -= dt;
    } else {
        sfxsource_setSoundId(D_80800EA0_chblackeye[rand_iBounded(0, 5)]);
        chblackeye_playSound(actor, D_80800E68_chblackeye);
        actor->actorDataf[3] = rand_fBounded(2.5f, 5.0f);
    }
    if (actor->actorDataf[7] > 0.0f) {
        actor->actorDataf[7] -= dt;
    } else {
        chblackeye_playSound(actor, D_80800E80_chblackeye);
        actor->actorDataf[7] = rand_fBounded(2.5f, 5.0f);
    }
}

void chblackeye_startDialogue(Actor *actor, s32 arg1) {
    s16 text;
    s32 flags;

    flags = 4;
    if (!flag_getAndSetValue(FLAG_0E4_UNK, 1)) {
        text = 0x100C;
        flags = 0xC;
    } else if (arg1 && !collectable_isCollected(0x19, 7)) {
        text = actor->unk6C_0 + 0x1010;
        flags = 0xC;
        if (actor->unk6C_0 < 2) {
            actor->unk6C_0++;
        } else {
            actor->unk6C_0 = 0;
        }
    } else {
        text = rand_iBounded(0x100D, 0x1010);
    }
    _subaddiedialog_show(actor->marker, text, flags, D_80800EAC_chblackeye, 0x6E);
    actor->unk74_30 = TRUE;
}

void chblackeye_updateBounds(Actor *actor) {
    s32 i;
    f32 temp;

    ml_vec3f_assign_value(&actor->actorDataf[0], -250.0f, 0.0f, -200.0f);
    ml_vec3f_assign_value(&actor->actorDataf[4], 250.0f, 450.0f, -950.0f);
    ml_vec3f_apply_scale(&actor->actorDataf[0], actor->scale);
    ml_vec3f_apply_scale(&actor->actorDataf[4], actor->scale);
    ml_vec3f_rotate_yaw(&actor->actorDataf[0], &actor->actorDataf[0], actor->rotation[1]);
    ml_vec3f_rotate_yaw(&actor->actorDataf[4], &actor->actorDataf[4], actor->rotation[1]);
    ml_vec3f_add(&actor->actorDataf[4], actor->position);
    ml_vec3f_add(&actor->actorDataf[0], actor->position);
    for (i = 0; i < 3; i++) {
        if (actor->actorDataf[i] < actor->actorDataf[i + 4]) {
            temp = actor->actorDataf[i + 4];
            actor->actorDataf[i + 4] = actor->actorDataf[i];
            actor->actorDataf[i] = temp;
        }
    }
}

void chblackeye_setPositionByState(Actor *actor, s32 state) {
    func_80102424(actor, state);
    switch (state) {
        case 1:
            ml_vec3f_copy(actor->actorDataf, actor->position);
            ml_translateAngleDist(actor->actorDataf, actor->rotation[1] + 180.0f, actor->scale * 350.0f);
            break;
        case 2:
        case 3:
            chblackeye_updateBounds(actor);
            break;
    }
}

void chblackeye_init(Actor *actor) {
    actor->unk64_20 = TRUE;
    actor->unk64_19 = collectable_isCollected(0x19, 7);
    if (!actor->unk64_19) {
        chblackeye_setPositionByState(actor, 1);
    } else {
        chblackeye_setPositionByState(actor, 3);
    }
}

void chblackeye_free(Actor *actor) {
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_free(actor, 1);
    }
}

void chblackeye_spawnParticles(Actor *actor) {
    f32 pos[3];
    s32 emitter;

    emitter = func_800B53A4(4);
    particleEmitter_setSpawnBoxRange(emitter, -5.0f * actor->scale, -10, -5.0f * actor->scale, 5.0f * actor->scale, -15, 5.0f * actor->scale);
    particleEmitter_setMinHeight(emitter, 350.0f * actor->scale);
    particleEmitter_setStartSizeRange(emitter, 0.06f * actor->scale, 0.1f * actor->scale);
    particleEmitter_setAlphaRange(emitter, 0.03f * actor->scale, 0.03f * actor->scale);
    particleEmitter_setSphericalVelocityRange(emitter, 25, actor->rotation[1] + 155.0f, 25, 45, actor->rotation[1] + 205.0f, 75);
    refPoints_getPosition((s32)actor->marker->unk4, 4, pos);
    func_800BABB8(emitter, pos, NULL, 1.0f, D_80800EB8_chblackeye);
}

void chblackeye_spawnSoundParticles(Actor *actor) {
    f32 pos[3];
    s32 emitter;

    emitter = func_800B53A4(10);
    particleEmitter_setSpawnBoxRange(emitter, -30.0f * actor->scale, 0, -30.0f * actor->scale, 30.0f * actor->scale, 0, 30.0f * actor->scale);
    particleEmitter_setMinHeight(emitter, 350.0f * actor->scale);
    particleEmitter_setStartSizeRange(emitter, 0.06f * actor->scale, 0.1f * actor->scale);
    particleEmitter_setAlphaRange(emitter, 0.03f * actor->scale, 0.03f * actor->scale);
    refPoints_getPosition((s32)actor->marker->unk4, 4, pos);
    func_800BABB8(emitter, pos, NULL, 1.0f, D_80800EE0_chblackeye);
    chblackeye_playSound(actor, D_80800E10_chblackeye);
}

void chblackeye_spawnImpact(Actor *actor) {
    f32 pos[3];

    ml_vec3f_assign_value(pos, 0.0f, 40.0f, -800.0f);
    ml_vec3f_apply_scale(pos, actor->scale);
    ml_vec3f_rotate_yaw(pos, pos, actor->rotation[1]);
    ml_vec3f_add(pos, actor->position);
    particleEmitter_spawnFromCommands(pos, pos, 1.0f, 3, D_80800F18_chblackeye);
    particleEmitter_spawnFromCommands(pos, pos, 1.0f, 1, D_80800F6C_chblackeye);
    chblackeye_playSound(actor, D_80800E20_chblackeye);
    actor->unk64_20 = FALSE;
}

void chblackeye_update(Actor *actor) {
    f32 timer;
    f32 bonePos[3];
    f32 pos[3];

    if (!actor->unk70_3) {
        return;
    }
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    chblackeye_updateSoundTimers(actor);
    switch (actor->unk70_10) {
        case 1:
            if (actor->unk7C_12 && actor_findReachedAnimTime(actor, D_80800FB8_chblackeye)) {
                chblackeye_spawnSoundParticles(actor);
            }
            if (actor_findReachedAnimTime(actor, D_80800FF8_chblackeye)) {
                chblackeye_playSound(actor, D_80800E00_chblackeye);
            } else if (actor_findReachedAnimTime(actor, D_80801004_chblackeye)) {
                chblackeye_playSound(actor, D_80800E50_chblackeye);
            }
            activePlayer_pushOutOfCylinder(actor->actorDataf, actor->scale * 600.0f, 0.0f, actor->scale * 250.0f);
            break;
        case 2:
            timer = actor_getAnimTimer(actor);
            if (actor_findReachedAnimTime(actor, D_8080101C_chblackeye)) {
                chblackeye_playSound(actor, D_80800E00_chblackeye);
            } else if (actor_findReachedAnimTime(actor, D_80801024_chblackeye)) {
                chblackeye_playSound(actor, D_80800E50_chblackeye);
            } else if (actor_isAnimAt(actor, 0.04f)) {
                chblackeye_playSound(actor, D_80800E60_chblackeye);
            } else if (actor_isAnimStopped(actor)) {
                chblackeye_setPositionByState(actor, 3);
            } else if (actor_isAnimAt(actor, 0.815f)) {
                chblackeye_spawnImpact(actor);
            }
            if (actor->unk7C_12 && timer > 0.73f && timer < 0.83f) {
                chblackeye_spawnParticles(actor);
            }
            activePlayer_pushOutOfBox(&actor->actorDataf[4], &actor->actorDataf[0]);
            break;
        case 3:
            activePlayer_pushOutOfBox(&actor->actorDataf[4], &actor->actorDataf[0]);
            break;
    }
    if (actor->unk7C_12) {
        refPoints_getPosition((s32)actor->marker->unk4, 4, bonePos);
        activePlayer_pushOutOfCylinder(bonePos, 10.0f, -50.0f, 50.0f);
    }
    if (!actor->unk74_30 && player_isCachedWithinRange(actor->position, 500) && activePlayer_canStartAction(1, 0)) {
        pos[0] = actor->position[0];
        pos[1] = actor->position[1] + 100.0f;
        pos[2] = actor->position[2];
        if (_subaddiedialog_isPlayerPressingButton(pos, 500, 0)) {
            chblackeye_startDialogue(actor, 1);
        } else if (actor->unk58 <= 0.0f) {
            chblackeye_startDialogue(actor, 0);
        }
    }
    if (actor->unk58 > 0.0f && !actor->unk74_30) {
        actor->unk58 -= time_getDelta();
    }
}

s32 chblackeye_eventHandler(Actor *actor, s32 event, Struct_chblackeye_eventArg arg2) {
    f32 nearPos[3];
    f32 farPos[3];

    switch (event) {
        case 0x29:
            _suexpression_initActorData(actor, 1, 0x6E);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
            return 1;
        case 0x2A:
            _suexpression_free(actor, 1);
            return 1;
        case 0x2E:
            actor->unk74_30 = FALSE;
            if (arg2.unk0 == 0x1012) {
                inventory_addValue(0x4E, 2);
                collectable_collectItem(0x19, 7);
                collectable_collectItem(0x1A, 7);
                soundEffect_play(0xE);
                actor->unk64_19 = TRUE;
                chblackeye_setPositionByState(actor, 2);
            }
            actor->unk58 = 25.0f;
            break;
        case 0x52:
            switch (actor->unk70_10) {
                case 1:
                case 2:
                    ml_vec3f_copy(nearPos, actor->position);
                    ml_translateAngleDist(nearPos, actor->rotation[1], -150.0f);
                    _gcdialogcamera_setScaledView(D_8080102C_chblackeye, actor->scale);
                    _gcdialogcamera_setFocusPosition(nearPos);
                    break;
                case 3:
                    ml_vec3f_copy(farPos, actor->position);
                    ml_translateAngleDist(farPos, actor->rotation[1], -450.0f);
                    _gcdialogcamera_setScaledView(D_8080103C_chblackeye, actor->scale);
                    _gcdialogcamera_setFocusPosition(farPos);
                    break;
            }
            break;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, actor->unk64_20);
            modelRender_setAppendageVisibility(4, 1);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chblackeye_getActorData()
{
    return &D_8080104C_chblackeye;
}
