#include "ch/biggafoot.h"
#include "gameflags.h"

typedef struct {
    f32 position[3];
    s32 unkC;
    f32 unk10;
    s32 unk14;
} Struct_chbiggafoot_Point;

void _capod_entrypoint_2(ActorMarker *, u32, s32);
void _capod_entrypoint_3(u32);
void _capod_entrypoint_6(ActorMarker *, s32, s32);
s32 _capod_hasUcamPassedTime(f32);
void _capod_entrypoint_20(ActorMarker *, s32, s32);
void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _dbmorph_applyTargets(void *, void *, void *, s32, void *);
void _gcdialogcamera_setScaledView(f32 *, f32);
s32 _glcutDll_isSpecialCutsceneActive(void);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, f32 *);
s32 _subaddiedialog_tryStartConfiguredDialog(Actor *, f32 *, s32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, Struct_chbiggafoot_Point *, s32);
s32 _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 _sudeflect_updateBoxPlayerCollisions(f32 *, f32 *, f32 *, f32 *, s32);
void _sudeflect_applyPlayerDeflect(s32, f32 *);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor *);
s32 actor_enableCollision(Actor *);
s32 actor_getAnimIndex(Actor *);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
f32 func_80013970(f32);
s32 game_isDemoActive(void);
void *modelbin_getMorphList(s32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void sfxsource_setFxMix(u8, s32);
void sfxsource_play(u8);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
int ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 ml_getYawBetween(f32 *, f32 *);
f32 func_800F3780(f32, void *, s16);
f32 character_getBoundingSphere(s32, f32 *);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
void character_setControlsLocked(u32, s32);
void *event_getPointerArg(void);
s32 actor_preDraw(Actor *);
void func_80101FDC(Actor *, u32);
void func_80102424(Actor *, s32);
void actor_turnToIdealYaw(Actor *, f32);
void func_80102BF8(Actor *, f32, f32, f32);
f32 func_80102D78(Actor *, f32 *);
void actor_setScale(Actor *, f32);
void *actor_getMorphVtxBuffer(Actor *, s32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
s32 actor_updateMovement(Actor *, s32);
s32 func_8010C9B0(f32 *, s32);
void sfxsource_playPooled(s32, s32, f32 *, s32 *);
f32 ml_clamp_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void *modelbin_getVtxList(s32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);

void chbiggafoot_handleDialogueEvent(Actor *actor, s32 arg1, s16 arg2);
void chbiggafoot_checkDialogue(Actor *actor);
s32 chbiggafoot_isPlayerNearby(Actor *actor);
void chbiggafoot_facePlayer(Actor *actor);
s32 chbiggafoot_isEncounterReady(Actor *actor);
void chbiggafoot_playAnimationSounds(Actor *this);
void chbiggafoot_startCutscene(Actor *actor);
void chbiggafoot_advanceCutscene(Actor *actor);
void chbiggafoot_playFootstepSound(Actor *actor);
void chbiggafoot_spawnFootParticles(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chbiggafoot_Anim;

void chbiggafoot_actor3E6_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chbiggafoot_actor3E6_free(Actor *actor);
void *func_80108ED0();
void chbiggafoot_actor3E6_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chbiggafoot_actor3E6_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chbiggafoot_actor44E_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chbiggafoot_actor44E_init(Actor *actor);
s32 chbiggafoot_actor44E_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s16 D_80801030_chbiggafoot[4] = { 128, 129, 130, 131 };
u8 D_80801038_chbiggafoot[4] = { 64, 128, 192, 255 };

Struct_chbiggafoot_Anim D_8080103C_chbiggafoot[11] = {
    { 0.0f, 0, 0 },
    { 12.54f, 0x389, 1 },
    { 12.54f, 0x389, 1 },
    { 1.16f, 0x38A, 2 },
    { 12.54f, 0x389, 1 },
    { 3.583f, 0x38B, 2 },
    { 3.583f, 0x38B, 2 },
    { 0.75f, 0x38C, 1 },
    { 0.75f, 0x38C, 1 },
    { 0.75f, 0x38C, 1 },
    { 12.54f, 0x389, 0x401 },
};

ActorData D_80801094_chbiggafoot = {
    /*0x0*/ 0xAB,
    /*0x2*/ 0x3E6,
    /*0x4*/ 0x81E,
    /*0x6*/ 1,
    /*0x8*/ D_8080103C_chbiggafoot,
    /*0xC*/ chbiggafoot_actor3E6_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.6f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x184,
    /*0x26*/ 0x120,
    /*0x28*/ chbiggafoot_actor3E6_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbiggafoot_actor3E6_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7402,
    /*0x40*/ chbiggafoot_actor3E6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808010DC_chbiggafoot = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x44E,
    /*0x4*/ 0x814,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbiggafoot_actor44E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbiggafoot_actor44E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chbiggafoot_actor44E_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80801124_chbiggafoot[3][2] = {
    { 0.0f, 0.0f },
    { 0.5f, 1.0f },
    { 1.0f, 0.0f },
};

f32 D_8080113C_chbiggafoot[3] = { -400.0f, -100.0f, -200.0f };
f32 D_80801148_chbiggafoot[3] = { 400.0f, 500.0f, 300.0f };
f32 D_80801154_chbiggafoot[2] = { 0.04f, 0.2f };
s32 D_8080115C_chbiggafoot[5] = { 0x00130601, 0x000A00D9, 0x00180001, 0x03E81388, 0x00000000 };
s32 D_80801170_chbiggafoot[6] = { 0x00130417, 0x000D010C, 0x01260016, 0x65900001, 0x03201388, 0x00000000 };
f32 D_80801188_chbiggafoot[4] = { 143.0f, 163.0f, 163.0f, 81.5f };
s32 D_80801198_chbiggafoot[7] = { 0x01C70190, 0x126F1270, 0x00000201, 0x12080000, 0x00A80000, 0x000C063C, 0x02000000 };
u32 D_808011B4_chbiggafoot[4] = { 0x001305EC, 0x000D0066, 0x00800018, 0x00000000 };
u32 D_808011C4_chbiggafoot[4] = { 0x0013049C, 0x000D00F3, 0x010C0016, 0x2EE00000 };
u32 D_808011D4_chbiggafoot[4] = { 0x001305BB, 0x000D00F3, 0x010C0016, 0x6D600000 };
f32 D_808011E4_chbiggafoot[4] = { 0.35f, 0.4f, 0.46f, -1.0f };
f32 D_808011F4_chbiggafoot[3] = { 0.5f, 0.6f, -1.0f };
u32 D_80801200_chbiggafoot[2] = { 0x001304BE, 0x00000000 };
u32 D_80801208_chbiggafoot[4] = { 0x0013061A, 0x00167530, 0x000A00CC, 0x00000000 };
u32 D_80801218_chbiggafoot[3] = { 0x001305EC, 0x000D00C0, 0x00D90000 };

s16 D_80801224_chbiggafoot[10] = {
    0x0013, 0x061A, 0x0106, 0x0018, 0x000A, 0x00CC, 0x0003, 0x0002,
    0x0000, 0x0000,
};

s32 D_80801238_chbiggafoot[3] = { 0x0013048D, 0x000A00D9, 0x00020000 };

s32 D_80801244_chbiggafoot[10] = {
    0x001D09DD, 0x00161200, 0x00150000, 0x004C0022, 0x01990200, 0x01330199, 0x001B012C, 0x02580017,
    0x00800000, 0x00000000,
};

ActorData* chbiggafoot_actor3E6_getActorData()
{
    return &D_80801094_chbiggafoot;
}

ActorData* chbiggafoot_actor44E_getActorData()
{
    return &D_808010DC_chbiggafoot;
}

void chbiggafoot_actor3E6_init(Actor *actor) {
    Struct_chbiggafoot_Point point;

    actor_setScale(actor, actor->scale * 1.6f);
    actor->actorDataf[4] = actor->actorDataf[5] = 0.0f;
    actor->actorDataf[6] = 0.0f;
    actor->unk50 = actor->rotation[1];
    if (game_isDemoActive()) {
        flag_setValueTrue(FLAG_1C7_UNK);
        flag_setValueFalse(FLAG_1CC_UNK);
    }
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(actor, 10);
    } else {
        if (flag_getValue(FLAG_1CC_UNK)) {
            actor_mark_delete(actor);
            return;
        }
        _subaddiemarker_findPoints(actor, 800, 50, &point, 1);
        ml_vec3f_copy(actor->actorDataf, point.position);
    }
    actor->actorDataf[7] = 3.0f;
}

void chbiggafoot_actor3E6_update(Actor *actor) {
    f32 position[3];
    f32 rotation[3];
    s32 state;

    timer_reachedZero(&actor->unk58);
    switch (actor->unk70_10) {
        case 1:
            chbiggafoot_facePlayer(actor);
            if (chbiggafoot_isEncounterReady(actor)) {
                character_setControlsLocked(character_getActiveIndex(), 1);
                func_80102424(actor, 4);
                func_80108B04(actor, 0);
                _subaddieDll_entrypoint_4(actor, 1);
            } else if (chbiggafoot_isPlayerNearby(actor)) {
                actor->unk64_20 = FALSE;
                func_80102424(actor, 3);
            } else {
                chbiggafoot_checkDialogue(actor);
            }
            break;
        case 2:
            chbiggafoot_facePlayer(actor);
            break;
        case 3:
            if (!actor->unk64_20 && actor_getAnimTimer(actor) > 0.35f) {
                actor_enableCollision(actor);
            }
            chbiggafoot_facePlayer(actor);
            if (actor_isAnimStopped(actor)) {
                actor_disableCollision(actor);
                func_80101FDC(actor, 1);
            }
            break;
        case 4:
            actor->unk54 = actor->unk50;
            func_80102BF8(actor, 0.15f, 5.0f, 120.0f);
            break;
        case 5:
            if (actor_isAnimAt(actor, 0.9f)) {
                chbiggafoot_startCutscene(actor);
            }
            break;
        case 6:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 7);
            }
            chbiggafoot_advanceCutscene(actor);
            break;
        case 7:
            chbiggafoot_advanceCutscene(actor);
            break;
        case 9:
            actor->unk54 = func_80102D78(actor, actor->actorDataf);
            actor->actorDataf[3] = func_800F3780(actor_getAnimTimer(actor), D_80801124_chbiggafoot, 3) * 400.0f;
            actor_turnToIdealYaw(actor, time_getDelta() * 100.0f);
            actor_updateMovement(actor, 0x1005);
            break;
    }
    state = actor->unk70_10;
    if (state >= 5 && state < 10) {
        actor->actorDataf[6] += time_getDelta() * 400.0f;
        actor->actorDataf[5] = ml_map_f(func_80013970(actor->actorDataf[6]), -1.0f, 1.0f, -0.2f, 0.0f);
        actor->actorDataf[4] = ml_moveTowards_f(actor->actorDataf[4], 1.0f, time_getDelta());
    }
    ml_vec3f_copy(position, actor->position);
    if (_sudeflect_updateSphereCollisions(actor->position, 140.0f, 160.0f, 10) & 2) {
        _sudeflect_applyPlayerDeflect(9, actor->position);
    }
    ml_translateAngleDist(position, actor->unk50, -250.0f);
    ml_vec3f_assign_value(rotation, 0.0f, actor->unk50, 0);
    _sudeflect_updateBoxPlayerCollisions(position, rotation, D_8080113C_chbiggafoot, D_80801148_chbiggafoot, 2);
    chbiggafoot_playAnimationSounds(actor);
}

void chbiggafoot_actor3E6_free(Actor *actor) {
    flag_setValueFalse(FLAG2_6CD_UNK);
}

s32 chbiggafoot_actor3E6_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            chbiggafoot_handleDialogueEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xB:
            if (arg2 == 0x50) {
                flag_setValueTrue(FLAG_1CC_UNK);
                actor_mark_delete(actor);
                _capod_entrypoint_3(0);
                return 4;
            }
            return 3;
        case 0xE:
            if (arg2 == 0x5A) {
                s32 i;
                Actor *other = actorList_getFromMarker(actor->unk3C);

                for (i = 0; i < 2; i++) {
                    if (_capod_hasUcamPassedTime(D_80801154_chbiggafoot[i])) {
                        sfxsource_playPooled(4, other->unk70_0, other->position, D_8080115C_chbiggafoot);
                        return 3;
                    }
                }
            }
            return 3;
        case 0x3F:
            actor_disableCollision(actor);
            actor->unk64_20 = TRUE;
            sfxsource_playPooled(1, actor->unk70_0, actor->position, D_80801170_chbiggafoot);
            if (!actor->unk64_19) {
                actor->unk64_19 = TRUE;
                _subaddiedialog_show(actor->marker, 0x12B1, 14, actor->position, 0xA8);
            }
            break;
        case 0x1F: {
            f32 weights[2];
            s32 model = *(s32 *)&arg2;

            weights[0] = weights[1] = ml_clamp_f(actor->actorDataf[4] + actor->actorDataf[5], 0.0f, 1.0f);
            _dbmorph_applyTargets(modelbin_getMorphList(model), actor_getMorphVtxBuffer(actor, model), modelbin_getVtxList(model), 1, weights);
            actor_preDraw(actor);
            break;
        }
        case 0x52:
            _gcdialogcamera_setScaledView(D_80801188_chbiggafoot, actor->scale);
            break;
        case 0x3D: {
            f32 position[3];
            Actor *spawned;

            character_setControlsLocked(character_getActiveIndex(), 0);
            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->unk50 - 40.0f, 100.0f);
            position[1] += 60.0f;
            spawned = func_80108528(0x44E, actor->actorDataf, ml_getYawBetween(actor->actorDataf, position), &actor);
            spawned->unk3C = actor->marker;
            actor->unk3C = spawned->marker;
            ml_vec3f_copy(spawned->actorDataf, position);
            ml_vec3f_copy(&spawned->actorDataf[4], actor->actorDataf);
            spawned->unk58 = spawned->actorDataf[3] = ml_vec3f_distance(actor->actorDataf, position) / 1600.0f;
            _capod_entrypoint_2(actor->marker, 0x23, 0);
            _capod_entrypoint_6(spawned->marker, 0x5A, 0x30);
            break;
        }
        case 0xA:
            func_80102424(actor, 5);
            break;
        default:
            return 0;
    }
    return 1;
}

void chbiggafoot_handleDialogueEvent(Actor *actor, s32 arg1, s16 arg2) {
    actor->unk58 = 1.5f;
    switch (arg1) {
        case 0x12B1:
            break;
        case 0x12B2:
            ml_vec3f_copy(actor->actorDataf, actor->position);
            ml_translateAngleDist(actor->actorDataf, actor->unk50, 1000.0f);
            func_80102424(actor, 9);
            _capod_entrypoint_6(actor->marker, 0x50, 0x2010);
            break;
        default:
            func_80102424(actor, 1);
            break;
    }
}

void chbiggafoot_checkDialogue(Actor *actor) {
    _subaddiedialog_tryStartConfiguredDialog(actor, actor->position, D_80801198_chbiggafoot);
}

s32 chbiggafoot_isPlayerNearby(Actor *actor) {
    f32 position[3];
    f32 yaw;
    s32 index;

    if (actor->unk58 > 0.0f) {
        return FALSE;
    }
    index = character_getActiveIndex();
    if (!character_canReadInput(index)) {
        return FALSE;
    }
    yaw = character_getBoundingSphere(index, position);
    return ml_isSphereTouchingSphere(position, yaw, actor->position, 180.0f);
}

void chbiggafoot_facePlayer(Actor *actor) {
    f32 position[3];

    if (func_800F6438(character_getActiveIndex())) {
        character_getCoords(character_getActiveIndex(), position);
        actor->unk54 = func_80102D78(actor, position);
        func_80102BF8(actor, 0.15f, 5.0f, 120.0f);
    }
}

s32 chbiggafoot_isEncounterReady(Actor *actor) {
    s32 inRange = func_8010C9B0(actor->position, 800);

    flag_setValue(FLAG2_6CD_UNK, inRange);
    if (!inRange) {
        actor->actorDataf[7] = 3.0f;
        return FALSE;
    }
    if (!character_canReadInput(character_getActiveIndex())) {
        return FALSE;
    }
    if (flag_getValue(FLAG3_9FB_UNK) && flag_getValue(FLAG_1C7_UNK)) {
        return timer_reachedZero(&actor->actorDataf[7]);
    }
    return FALSE;
}

void chbiggafoot_playAnimationSounds(Actor *this) {
    switch (actor_getAnimIndex(this)) {
        case 0x389:
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_808011B4_chbiggafoot, 0.75f);
            _subaddieaudioquick_playAtAnimTimes(this, this->position, D_808011D4_chbiggafoot, D_808011F4_chbiggafoot);
            _subaddieaudioquick_playAtAnimTimes(this, this->position, D_808011C4_chbiggafoot, D_808011E4_chbiggafoot);
            break;
        case 0x38B:
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_80801200_chbiggafoot, 0.12f);
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_80801208_chbiggafoot, 0.62f);
            break;
        case 0x38A:
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_80801218_chbiggafoot, 0.35f);
            break;
    }
}

void chbiggafoot_startCutscene(Actor *actor) {
    func_80102424(actor, 6);
    actor->unk3C = NULL;
    actor->unk6C_0 = 0;
    actor->actorDataf[3] = 1.0f;
    _capod_entrypoint_20(actor->marker, D_80801030_chbiggafoot[0], 0x10);
    chbiggafoot_playFootstepSound(actor);
}

void chbiggafoot_advanceCutscene(Actor *actor) {
    s32 index;

    if (timer_reachedZero(&actor->actorDataf[3])) {
        actor->unk6C_0++;
        index = actor->unk6C_0;
        if (index == 4) {
            _capod_entrypoint_20(actor->marker, 0x7F, 0x10);
            _subaddiedialog_show(actor->marker, 0x12B2, 6, actor->position, 0xA8);
            func_80102424(actor, 8);
            return;
        }
        _capod_entrypoint_20(actor->marker, D_80801030_chbiggafoot[index], 0x10);
        chbiggafoot_playFootstepSound(actor);
        actor->actorDataf[3] = 1.0f;
    }
}

void chbiggafoot_playFootstepSound(Actor *actor) {
    u8 sfx = sfxsource_playSoundList(0, NULL, D_80801224_chbiggafoot);

    sfxsource_setFxMix(sfx, D_80801038_chbiggafoot[actor->unk6C_0]);
    sfxsource_play(sfx);
}

void chbiggafoot_actor44E_init(Actor *actor) {
    actor_setScale(actor, 1.4f);
}

void chbiggafoot_actor44E_update(Actor *actor) {
    s32 done = timer_reachedZero(&actor->unk58);
    f32 t;
    f32 position[3];

    t = ml_map_f(actor->unk58, 0.0f, actor->actorDataf[3], 1.0f, 0.0f);
    ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], actor->actorDataf, t);
    chbiggafoot_spawnFootParticles(actor);
    if (actor->unk70_10 == 1 && done) {
        ml_vec3f_copy(position, actor->position);
        _chexploder_queueAtPosition(actor, position, 0xB);
        _subaddieaudioquick_playSound(actor, actor->position, D_80801238_chbiggafoot);
        func_80101FDC(actor, 2);
        event_sendToActorByMarker(actor->unk3C, 0xA, 0);
    }
}

s32 chbiggafoot_actor44E_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor *exploder;

    switch (arg1) {
        case 0x90:
            exploder = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(exploder, 1, 2);
            _chexploder_setVelocityRange(exploder, 400.0f, 500.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

void chbiggafoot_spawnFootParticles(Actor *actor) {
    particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 1, D_80801244_chbiggafoot);
}
