#include "common.h"
#include "gameflags.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 unk0[4];
} Struct_charmouredcaveman_floats;
typedef struct {
    s16 unk0[4];
} Struct_charmouredcaveman_shorts;

s16 player_hasTarget(void);
s32 player_getCachedTransformation(void);
s32 _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
s32 func_8010C9B0(f32 *, s32);
s32 actor_updateMovement(Actor *, s32);
f32 func_8010CD28(Actor *);
void func_80102BF8(Actor *, f32, f32, f32);
void func_80102424(Actor *, s32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
s32 actor_enableCollision(Actor *);
s32 actor_disableCollision(Actor *);
void actor_mark_delete(Actor *);
s32 _subaddiefade_getAlpha(Actor *);
void _subaddiefade_startFadeOutAndHold(Actor *);
s32 _sueggmisc_isEggActor(ActorMarker *);
void actorMarker_getPosition(ActorMarker *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_absBalancedNormalizeAngle_diff_f(f32, f32);
void actor_spawnHitEffectAtCenter(Actor *, ActorMarker *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void actor_getCenterPosition(Actor *, f32 *);
void _spawnQueue_bundleWithYaw_f32();
u32 character_getActiveIndex(void);
s32 flag_countSet(GameFlag, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void ml_vec3f_copy(f32 *, f32 *);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxsource_setVolume(u8, s32);
void sfxsource_play(u8);
f32 rand_fBounded(f32, f32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s16 *, f32);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, s16 *, f32 *);
void rumble_playEven(s32, f32, f32);
s32 camShake_play(s32, f32, f32);

void charmouredcaveman_playFootstepEffects(Actor *actor);
void charmouredcaveman_playAnimationSounds(Actor *actor);
void charmouredcaveman_playImpactEffects(Actor *actor);
void charmouredcaveman_playMovementSound(Actor *actor);
void charmouredcaveman_startDialogue(Actor *actor);
void charmouredcaveman_updateDialogueState(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_charmouredcaveman_Anim;

void charmouredcaveman_update(Actor *actor);
void charmouredcaveman_init(Actor *actor);
s32 charmouredcaveman_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_charmouredcaveman_Anim D_80800AE0_charmouredcaveman[8] = {
    { 0.0f, 0, 0 },
    { 5.1f, 0x430, 1 },
    { 5.1f, 0x430, 1 },
    { 3.2f, 0x431, 2 },
    { 1.1f, 0x432, 2 },
    { 1.5f, 0x433, 2 },
    { 1.5f, 0x433, 132 },
    { 3.2f, 0x431, 1 },
};

ActorData D_80800B20_charmouredcaveman = {
    /*0x0*/ 0x313,
    /*0x2*/ 0x3AB,
    /*0x4*/ 0x8FF,
    /*0x6*/ 1,
    /*0x8*/ D_80800AE0_charmouredcaveman,
    /*0xC*/ charmouredcaveman_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 2.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4080,
    /*0x26*/ 0x124,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ charmouredcaveman_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8410,
    /*0x3E*/ 0x4410,
    /*0x40*/ charmouredcaveman_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800B68_charmouredcaveman[4] = { 200.0f, 200.0f, 200.0f, 120.0f };

s16 D_80800B78_charmouredcaveman[22] = {
    0x001D, 0x09E3, 0x0015, 0x0000, 0x0099, 0x0022, 0x0038, 0x0042,
    0x0023, 0x002E, 0x002B, 0x0066, 0x0080, 0x002D, 0x012C, 0x0190,
    0x000B, 0x0014, 0x001E, 0x0005, 0x0000, 0x0000,
};

s16 D_80800BA4_charmouredcaveman[6] = { 0x0013, 0x0415, 0x000D, 0x00F3, 0x010C, 0x0000 };
s16 D_80800BB0_charmouredcaveman[6] = { 0x0013, 0x041D, 0x000D, 0x010C, 0x0126, 0x0000 };
f32 D_80800BBC_charmouredcaveman[4] = { 0.44f, 0.54f, 0.62f, -1.0f };
Struct_charmouredcaveman_floats D_80800BCC_charmouredcaveman = { { 0.15f, 0.25f, 0.35f, 0.45f } };
Struct_charmouredcaveman_floats D_80800BDC_charmouredcaveman = { { 0.9f, 1.1f, 1.05f, 1.0f } };
Struct_charmouredcaveman_shorts D_80800BEC_charmouredcaveman = { { 0x5BC, 0x5BD, 0x5BD, 0x5BC } };
Struct_charmouredcaveman_shorts D_80800BF4_charmouredcaveman = { { 0x6D60, 0x55F0, 0x55F0, 0x55F0 } };
s16 D_80800BFC_charmouredcaveman[6] = { 0x0306, 0x0001, 0x00C8, 0x0BB8, 0x0007, 0x0000 };
s16 D_80800C08_charmouredcaveman[6] = { 0x0013, 0x05BC, 0x000D, 0x0099, 0x00B3, 0x0000 };
s16 D_80800C14_charmouredcaveman[6] = { 0x0013, 0x0417, 0x000D, 0x00F3, 0x010C, 0x0000 };
s16 D_80800C20_charmouredcaveman[7] = { 0x0013, 0x05B6, 0x000D, 0x00F3, 0x010C, 0x0018, 0x0000 };

ActorData* charmouredcaveman_getActorData()
{
    return &D_80800B20_charmouredcaveman;
}

void charmouredcaveman_init(Actor *actor) {
    s32 index;

    index = actor->unk74_7 - 0x32;
    actor->actorData[5] = index;
    actor->actorData[4] = index + 0x17A;
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 7);
    } else {
        if (flag_getValue(FLAG_05D_UNK)) {
            if (flag_getMultipleValue(FLAG_17A_UNK, 5) == actor->actorData[5] && !collectable_isCollected(0x31, 1)) {
                collectable_spawnItem(0x31, 1, actor->position, 3, NULL);
            }
            actor_mark_delete(actor);
            return;
        }
        if (flag_getValue(actor->actorData[4])) {
            actor_mark_delete(actor);
            return;
        }
    }
    actor_updateMovement(actor, 0x1000);
}

void charmouredcaveman_update(Actor *actor) {
    s32 canMove;
    s32 hasTarget;
    s32 touched;
    s32 value;

    canMove = TRUE;
    hasTarget = player_hasTarget();
    touched = FALSE;
    if (actor->unk70_10 != 6) {
        touched = _sudeflect_updateCylinderCollisions(actor->position, 250.0f, -10.0f, 140.0f, 0xA) & 8;
    }
    switch (actor->unk70_10) {
        case 1:
            charmouredcaveman_playFootstepEffects(actor);
            if (touched) {
                charmouredcaveman_updateDialogueState(actor);
            }
            if (hasTarget && player_getCachedTransformation() != 0x11 && func_8010C9B0(actor->position, 0x190)) {
                actor->unk64_19 = FALSE;
                func_80102424(actor, 4);
            }
            break;
        case 2:
            charmouredcaveman_playFootstepEffects(actor);
            canMove = FALSE;
            break;
        case 3:
            charmouredcaveman_playAnimationSounds(actor);
            if (actor_isAnimStopped(actor)) {
                value = actor->unk64_20 ? 2 : 1;
                func_80102424(actor, value);
            }
            break;
        case 4:
            charmouredcaveman_playImpactEffects(actor);
            if (actor_isAnimStopped(actor)) {
                if (actor->unk64_19) {
                    charmouredcaveman_startDialogue(actor);
                } else {
                    func_80102424(actor, 1);
                }
            }
            break;
        case 5:
            canMove = FALSE;
            charmouredcaveman_playMovementSound(actor);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 6);
                _subaddiefade_startFadeOutAndHold(actor);
            }
            break;
        case 6:
            canMove = FALSE;
            value = !_subaddiefade_getAlpha(actor) ? FALSE : TRUE;
            actor->unk74_20 = actor->unk64_16 = value;
            break;
        case 7:
            charmouredcaveman_playAnimationSounds(actor);
            break;
    }
    if (canMove && hasTarget) {
        if (player_getCachedTransformation() != 0x11) {
            actor->unk54 = func_8010CD28(actor);
        }
        func_80102BF8(actor, 0.3f, 3.0f, 300.0f);
    }
}

s32 charmouredcaveman_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40: {
            ActorMarker *other = *(ActorMarker **)&arg2;
            f32 otherPosition[3];
            f32 yaw;
            f32 position[3];
            s32 isFirst;
            s32 dialogId;

            if (other->unk24_22 == 0x270 && !_sueggmisc_isEggActor(other) && actor->marker->unk18_17 == 1) {
                actorMarker_getPosition(other, otherPosition);
                yaw = ml_getYawBetween(actor->position, otherPosition);
                if (ml_absBalancedNormalizeAngle_diff_f(yaw, actor->rotation[1]) > 100.0f) {
                    actor_spawnHitEffectAtCenter(actor, other);
                    actor_disableCollision(actor);
                    func_80102424(actor, 5);
                    _subaddieDll_entrypoint_4(actor, 1);
                    actor_getCenterPosition(actor, position);
                    _chbaddiesetup_addCallbackWithFiveArgs(_spawnQueue_bundleWithYaw_f32, 4, *(s32 *)&position[0], *(s32 *)&position[1], *(s32 *)&position[2], *(s32 *)&actor->rotation[1]);
                    isFirst = flag_getMultipleValue(FLAG_17A_UNK, 5) == 0;
                    flag_setValueTrue(actor->actorData[4]);
                    if (isFirst) {
                        dialogId = 0x17E3;
                    } else if (flag_getMultipleValue(FLAG_17A_UNK, 5) == 0x1F) {
                        dialogId = 0x1806;
                        flag_setValueTrue(FLAG_05D_UNK);
                        flag_setMultipleValue(FLAG_17A_UNK, actor->actorData[5], 5);
                        collectable_spawnItem(0x31, 1, actor->position, 1, NULL);
                    } else {
                        dialogId = 0x17E4;
                    }
                    _subaddiedialog_show(actor->marker, dialogId, 0x44, actor->position, 0xA6);
                    actor->unk74_17 = FALSE;
                    return 1;
                }
            }
        }
        case 0x3E:
        case 0x3F: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (marker->unk24_22 == 0 && character_includedInTransformMask(marker->unk18_5, 0x10000)) {
                return 0;
            }
            charmouredcaveman_updateDialogueState(actor);
            actor_spawnHitEffectAtCenter(actor, *(ActorMarker **)&arg2);
            break;
        }
        case 0x30:
            return 5 - flag_countSet(FLAG_17A_UNK, 5);
        case 0x2E: {
            s16 dialog = *(s16 *)&arg2;

            switch (dialog) {
                case 0x17E2:
                    flag_setValueTrue(FLAG2_66C_UNK);
                    actor->unk64_20 = FALSE;
                    actor_enableCollision(actor);
                    func_80102424(actor, 1);
                    break;
                default:
                    actor_mark_delete(actor);
                    break;
            }
            break;
        }
        case 0x52:
            _gcdialogcamera_setScaledView(D_80800B68_charmouredcaveman, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

void charmouredcaveman_playFootstepEffects(Actor *actor) {
    s32 played;
    f32 top[3];
    f32 bottom[3];

    played = _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80800BA4_charmouredcaveman, D_80800BBC_charmouredcaveman);
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800BB0_charmouredcaveman, 0.83f);
    if (played && actor->unk7C_12) {
        ml_vec3f_copy(top, actor->position);
        top[1] += actor->scale * 180.0f;
        ml_vec3f_copy(bottom, top);
        bottom[1] -= actor->scale * 10.0f;
        particleEmitter_spawnFromCommands(top, bottom, 1.0f, 8, D_80800B78_charmouredcaveman);
    }
}

void charmouredcaveman_playAnimationSounds(Actor *actor) {
    Struct_charmouredcaveman_floats times = D_80800BCC_charmouredcaveman;
    Struct_charmouredcaveman_floats volumes = D_80800BDC_charmouredcaveman;
    Struct_charmouredcaveman_shorts sfxIds = D_80800BEC_charmouredcaveman;
    Struct_charmouredcaveman_shorts frequencies = D_80800BF4_charmouredcaveman;
    s32 i;

    if (!actor->unk5F) {
        actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80800BFC_charmouredcaveman);
    }
    for (i = 0; i < 4; i++) {
        if (actor_isAnimAt(actor, times.unk0[i])) {
            sfxsource_setSfxId(actor->unk5F, sfxIds.unk0[i]);
            sfxsource_setPitch(actor->unk5F, volumes.unk0[i] + rand_fBounded(-0.02f, 0.02f));
            sfxsource_setVolume(actor->unk5F, frequencies.unk0[i]);
            sfxsource_play(actor->unk5F);
            break;
        }
    }
}

void charmouredcaveman_playImpactEffects(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800C08_charmouredcaveman, 0.3f);
    if (_subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800C14_charmouredcaveman, 0.5f)) {
        rumble_playEven(0, 1.0f, 0.4f);
        camShake_play(0, 20.0f, 0.85f);
    }
}

void charmouredcaveman_playMovementSound(Actor *actor) {
    _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800C20_charmouredcaveman, 0.1f);
}

void charmouredcaveman_startDialogue(Actor *actor) {
    actor->unk64_19 = FALSE;
    if (!flag_getValue(FLAG2_66C_UNK)) {
        _subaddiedialog_show(actor->marker, 0x17E2, 0xE, actor->position, 0xA6);
        actor->unk64_20 = TRUE;
        actor_disableCollision(actor);
    }
    func_80102424(actor, 3);
}

void charmouredcaveman_updateDialogueState(Actor *actor) {
    switch (actor->unk70_10) {
        case 3:
            break;
        case 4:
            actor->unk64_19 = TRUE;
            break;
        default:
            charmouredcaveman_startDialogue(actor);
            break;
    }
}
