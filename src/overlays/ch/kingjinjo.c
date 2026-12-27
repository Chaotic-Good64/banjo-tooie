#include "common.h"
#include "gameflags.h"
#include "su/baddiedialog.h"

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
    u8 pad5C[0x10];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chkingjinjo_9FC;

typedef struct {
    u8 pad0[0x65];
    u8 unk65;
    u8 pad66[0x8];
    u16 unk6E;
} Struct_ch_kingjinjo_func_80800D80_chkingjinjo_arg0;

typedef struct {
    u8 pad0[0x64];
    s32 unk64;
    u8 pad68[0x4];
    s32 unk6C;
} Struct_ch_kingjinjo_func_80800F74_chkingjinjo_arg0;

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chkingjinjo_C60;

typedef struct {
    u8 pad0[6];
    u16 unk6;
    u8 pad8[4];
    f32 unkC;
} Struct_chkingjinjo_18;

s32 func_8010D5DC(s32, s32);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s16 *);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, s16 *, f32 *);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
s32 func_800C0638(void);
s32 player_isCachedWithinRange(f32 *, s32);
s16 player_canCachedPlayerReadInput(void);
f32 func_8010CD28(Actor *);
s32 rand_iBounded(s32, s32);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
void _subaddierouteDll_updateRandomYaw(Actor *, void *, s32, u32, f32, s32, s32);
void _subaddierouteDll_updateIdealYaw(Actor *, void *, s32, f32, f32, f32);
void _subaddierouteDll_cacheRouteNodes(Actor *);
s32 actor_updateMovement(Actor *, s32);
s32 func_8010C9B0(f32 *, s32);
int player_isInActorViewAngle(Actor *, f32, f32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void sfxsource_stop(u8);
void func_80102BF8(Actor *, f32, f32, f32);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
s32 actor_isAnimTimerInRange(Actor *, f32, f32);
void *_suexpression_get(Actor *);
void _suexpression_setPlayerGazeSuppression(void *, s32);
void _suexpression_update(void *, ActorMarker *, u32);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_setGazeAngleLimits(void *, f32, f32);
void _suexpression_setGazeRange(void *, s32);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void character_resetDrone(s32);
void func_800F49A8(s32, s32);
void character_setDroneCallback(s32, void *, ActorMarker *);
void character_droneToPositionAtSpeed(s32, f32 *, f32);
u32 _gcgoto_warpToMap(u32, u32);
s32 actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
s32 actor_getAnimIndex(Actor *);
void ml_translateAngleDist(f32 *, f32, f32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setFocusRotation(f32 *);
void* actor_getAdditionalMem(Actor*, u32);
s32 _glcutDll_isSpecialCutsceneActive();
void func_80102424(Actor*, s32);
s32 flag_getValue(GameFlag index);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 _subaddieDll_updateActorSurface(Actor*);
s32 actor_enableCollision(Actor*);
s32 actor_updateGroundShadow(Actor*);
void actor_mark_delete(Actor*);
void _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
f32 rand_fBounded(f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_add(f32[3], f32[3]);
void _sudeflect_updateBoxCollisions(f32 *, f32 *, s32);

void chkingjinjo_updateEventState(Actor *this, s32 arg1, s32 arg2);
void chkingjinjo_handleDialog(Actor *actor, subaddiedialog_UnkStruct0 *dialog);
void chkingjinjo_setCameraPosition(Actor *actor);
s32 chkingjinjo_updateDialogStateCamera(Actor *actor, s32 arg1, s32 arg2);
void chkingjinjo_stopCamera(Actor *this);
void chkingjinjo_updateDialogCamera(Actor *this, s32 arg1, s32 arg2);
void chkingjinjo_switchCamera(s32 *arg0, s32 arg1, s32 arg2);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chkingjinjo_Anim;

void chkingjinjo_actor438_update(Actor *actor);
void chkingjinjo_actor438_free(s32 arg0);
void chkingjinjo_actor438_init(Actor *arg0);
s32 chkingjinjo_actor438_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chkingjinjo_actor147_update(Actor *this);
void chkingjinjo_actor147_draw(Struct_ch_kingjinjo_func_80800F74_chkingjinjo_arg0 *arg0, s32 arg1);
void chkingjinjo_actor147_init(Struct_ch_kingjinjo_func_80800D80_chkingjinjo_arg0 *arg0);
s32 chkingjinjo_actor147_eventHandler(s32 arg0, s32 arg1, s32 arg2);

Struct_chkingjinjo_Anim D_80801130_chkingjinjo[12] = {
    { 0.0f, 0, 0 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
    { 1.83f, 0x3A6, 1 },
    { 1.05f, 0x3A8, 2 },
    { 1.83f, 0x3A7, 2 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
    { 12.29f, 0x3A9, 1 },
};

Struct_chkingjinjo_Anim D_80801190_chkingjinjo[3] = {
    { 0.0f, 0, 0 },
    { 12.29f, 0x3AA, 1 },
    { 0.0f, 0, 0 },
};

ActorData D_808011A8_chkingjinjo = {
    /*0x0*/ 0x3B,
    /*0x2*/ 0x438,
    /*0x4*/ 0x896,
    /*0x6*/ 3,
    /*0x8*/ D_80801130_chkingjinjo,
    /*0xC*/ chkingjinjo_actor438_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x385,
    /*0x26*/ 0x520,
    /*0x28*/ chkingjinjo_actor438_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x10,
    /*0x32*/ 0,
    /*0x34*/ chkingjinjo_actor438_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chkingjinjo_actor438_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808011F0_chkingjinjo = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x147,
    /*0x4*/ 0x898,
    /*0x6*/ 1,
    /*0x8*/ D_80801190_chkingjinjo,
    /*0xC*/ chkingjinjo_actor147_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chkingjinjo_actor147_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x504,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chkingjinjo_actor147_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chkingjinjo_actor147_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct0 D_80801238_chkingjinjo = { 0, 350, 0, 0x14FE, 513, 0x1208, 0, 174, 0, 14, 6, 60, 4 };
s16 D_80801254_chkingjinjo[8] = { 0x0306, 0x0013, 0x0697, 0x000D, 0x00F3, 0x010C, 0x0011, 0x0000 };
s16 D_80801264_chkingjinjo[8] = { 0x0013, 0x0531, 0x000D, 0x008C, 0x00A6, 0x0018, 0x0000, 0x0000 };
s16 D_80801274_chkingjinjo[8] = { 0x0013, 0x0617, 0x000D, 0x008C, 0x00A6, 0x0018, 0x0000, 0x0000 };
subaddiedialog_UnkStruct0 D_80801284_chkingjinjo = { 421, 350, 0x1556, 0x1557, 513, 0x1208, 0, 174, 0, 14, 6, 60, 10 };
f32 D_808012A0_chkingjinjo[4] = { 400.0f, 300.0f, 130.0f, 180.0f };
f32 D_808012B0_chkingjinjo[4] = { 450.0f, 150.0f, 250.0f, 250.0f };
s16 D_808012C0_chkingjinjo[8] = { 0x0013, 0x05CA, 0x000D, 0x00F3, 0x010C, 0x0016, 0x6590, 0x0000 };
s16 D_808012D0_chkingjinjo[6] = { 0x0013, 0x0562, 0x000D, 0x0140, 0x0159, 0x0000 };
s16 D_808012DC_chkingjinjo[6] = { 0x0013, 0x0562, 0x000D, 0x0119, 0x0133, 0x0000 };
f32 D_808012E8_chkingjinjo[4] = { 0.71f, 0.78f, 0.86f, -1.0f };
f32 D_808012F8_chkingjinjo[3] = { 0.55f, 0.58f, -1.0f };
f32 D_80801304_chkingjinjo[3] = { 0.76f, 0.84f, -1.0f };

ActorData* chkingjinjo_actor438_getActorData()
{
    return &D_808011A8_chkingjinjo;
}

ActorData* chkingjinjo_actor147_getActorData()
{
    return &D_808011F0_chkingjinjo;
}

void chkingjinjo_actor438_init(Actor *arg0) {
    Struct_chkingjinjo_18 *mem;
    s32 pad[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_isSpecialCutsceneActive()) {
        func_80102424(arg0, 0xB);
        arg0->unk74_20 = FALSE;
    } else if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
        _subaddiemarker_findPoints(arg0, 0x154, 0x32, sp2C, 1);
        ml_vec3f_copy(arg0->position, sp2C);
        arg0->rotation[1] = rand_fBounded(0.0f, 360.0f);
        _subaddieDll_updateActorSurface(arg0);
        _subaddierouteDll_initSearchResult(arg0, mem, arg0->position);
        func_80102424(arg0, 6);
        actor_enableCollision(arg0);
        actor_updateGroundShadow(arg0);
        arg0->unk74_20 = TRUE;
        arg0->unk58 = rand_fBounded(8.0f, 12.0f);
        mem->unkC = rand_fBounded(4.0f, 6.0f);
        arg0->unk7A_1 = TRUE;
    } else if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY)) {
        if (!flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1)) {
            actor_mark_delete(arg0);
        } else {
            func_80102424(arg0, 9);
            arg0->unk74_20 = FALSE;
        }
    } else {
        arg0->unk74_20 = FALSE;
    }
}

void chkingjinjo_actor438_update(Actor *actor) {
    Struct_chkingjinjo_18 *mem;
    f32 position[3];

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 3:
            chkingjinjo_handleDialog(actor, &D_80801238_chkingjinjo);
            break;
        case 5:
            if (timer_reachedZero(&actor->unk58)) {
                character_getCoords(character_getActiveIndex(), position);
                position[1] += 200.0f;
                collectable_spawnItem(0x5A, 1, position, 1, NULL);
                func_80102424(actor, 4);
            }
            break;
        case 6:
            if (timer_reachedZero(&mem->unkC)) {
                if (!actor->unk5F) {
                    actor->unk5F = _subaddieaudioquick_newSoundSource(actor, actor->position);
                }
                actor->unk5F = sfxsource_playSoundList(actor->unk5F, actor->position, D_80801254_chkingjinjo);
                mem->unkC = rand_fBounded(4.0f, 6.0f);
            }
            if (!func_800C0638() && player_isCachedWithinRange(actor->position, 0x3E8) && timer_reachedZero_dupe(&actor->unk58)) {
                s32 dialogId = rand_iBounded(0, 6) + 0x152F;

                _subaddiedialog_show(actor->marker, dialogId, 0x44, actor->position, 0xA5);
                actor->unk58 = rand_fBounded(8.0f, 12.0f);
            }
            if (player_canCachedPlayerReadInput() && actor_isWithinActiveRegion(actor)) {
                actor->unk54 = func_8010CD28(actor);
            }
            actor->actorDataf[3] = actor->scale * 60.0f;
            _subaddierouteDll_findOpenRouteDirection(actor, mem, actor->rotation[1], actor->unk54, 400.0f, 0x4000);
            _subaddierouteDll_updateRandomYaw(actor, mem, mem->unk6, 0x7F, 0.2f, 0x14, 0x28);
            _subaddierouteDll_updateIdealYaw(actor, mem, mem->unk6, 0.1f, 4.0f, 80.0f);
            actor_updateMovement(actor, 0x1405);
            if (func_8010C9B0(actor->position, 0xC8) && player_isInActorViewAngle(actor, 180.0f, 60.0f)) {
                func_80102424(actor, 8);
            }
            break;
        case 7:
            if (actor_isAnimAt(actor, 0.3f)) {
                if (actor->unk5F && sfxsource_isPlaying(actor->unk5F)) {
                    sfxsource_stop(actor->unk5F);
                }
                _subaddieaudioquick_playSound(actor, actor->position, D_80801264_chkingjinjo);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 6);
            }
            break;
        case 8:
            if (player_canCachedPlayerReadInput() && actor_isWithinActiveRegion(actor)) {
                actor->unk54 = func_8010CD28(actor);
            }
            func_80102BF8(actor, 0.1f, 4.0f, 80.0f);
            if (actor_isAnimAt(actor, 0.3f)) {
                if (actor->unk5F && sfxsource_isPlaying(actor->unk5F)) {
                    sfxsource_stop(actor->unk5F);
                }
                _subaddieaudioquick_playSound(actor, actor->position, D_80801274_chkingjinjo);
            }
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 6);
            }
            break;
        case 9:
            chkingjinjo_handleDialog(actor, &D_80801284_chkingjinjo);
            break;
    }
    if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
        character_pushOutOfCylinder(character_getActiveIndex(), actor->position, actor->scale * 300.0f, 0, actor->scale * 90.0f);
    } else if (actor_getAnimIndex(actor) == 0x3A9 && actor_isAnimTimerInRange(actor, 0.55f, 0.95f)) {
        _suexpression_setPlayerGazeSuppression(_suexpression_get(actor), 1);
    }
    _suexpression_update(_suexpression_get(actor), actor->marker, 0);
}

s32 chkingjinjo_actor438_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            chkingjinjo_updateEventState(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x3F:
            if (actor->unk70_10 != 7) {
                func_80102424(actor, 7);
            }
            break;
        case 0x52:
            chkingjinjo_setCameraPosition(actor);
            break;
        case 0x95: {
            Actor *other;
            void *expression;

            other = _subaddiefind_findActorByPropId(0x147, 0);
            if (other != NULL) {
                actor->unk3C = other->marker;
            } else {
                actor->unk3C = NULL;
            }
            if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
                actor_setModelKeepAnimCtrl(actor, 0x897, actor->marker->unk16);
                _subaddierouteDll_cacheRouteNodes(actor);
            } else {
                if (!flag_getValue(FLAG_1A5_UNK) && !flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) && !_glcutDll_isSpecialCutsceneActive()) {
                    f32 unused[3];
                    f32 position[3];
                    s32 character;

                    character = character_getActiveIndex();
                    _subaddiemarker_findPoints(actor, 0x154, 0x33, position, 1);
                    character_resetDrone(character);
                    func_800F49A8(character, 1);
                    character_setDroneCallback(character, func_8010D5DC, actor->marker);
                    character_droneToPositionAtSpeed(character, position, 300.0f);
                    chkingjinjo_switchCamera((s32 *)actor, 5, 0x20);
                    func_80102424(actor, 1);
                }
                actor_setModelKeepAnimCtrl(actor, 0x896, actor->marker->unk16);
            }
            if (actor->unk70_10 == 2) {
                f32 unused[3];
                f32 position[3];
                s32 character;

                character = character_getActiveIndex();
                _subaddiemarker_findPoints(actor, 0x154, 0x34, position, 1);
                character_resetDrone(character);
                func_800F49A8(character, 1);
                character_setDroneCallback(character, func_8010D5DC, actor->marker);
                character_droneToPositionAtSpeed(character, position, 300.0f);
                chkingjinjo_switchCamera((s32 *)actor, 0x17, 0x2020);
            }
            expression = _suexpression_initActorData(actor, 1, flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED) ? 0xA5 : 0xAE);
            _suexpression_setGazeAngleLimits(expression, 60.0f, 20.0f);
            _suexpression_setGazeRange(expression, 0x5DC);
            break;
        }
        case 0x57:
            return chkingjinjo_updateDialogStateCamera(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0xB:
            if (arg2 == 1) {
                chkingjinjo_updateDialogCamera(actor, 3, 1);
                _subaddiedialog_show(actor->marker, 0x1535, 6, actor->position, 0xAE);
                return 4;
            }
            return 3;
        case 0x32:
            switch (actor->unk70_10) {
                case 1:
                    _subaddiedialog_show(actor->marker, 0x14FD, 0xE, actor->position, 0xAE);
                    break;
                case 2:
                    _gcgoto_warpToMap(0x142, 1);
                    break;
            }
            break;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

void chkingjinjo_actor438_free(s32 arg0) {
    chkingjinjo_stopCamera((Actor *)arg0);
    _suexpression_free(arg0, 1);
}

void chkingjinjo_updateEventState(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x14FD:
            flag_setValueTrue(FLAG_1A5_UNK);
            chkingjinjo_switchCamera((s32 *)this, 1, 0x30);
            func_80102424(this, 5);
            ((Struct_chkingjinjo_9FC *)this)->unk58 = 0.4f;
            break;
        case 0x1535:
            chkingjinjo_stopCamera(this);
            func_80102424(this, 2);
            _glcutDll_startCutscene(0x143, 0x65);
            break;
        default:
            if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
                break;
            }
            if (((Struct_chkingjinjo_9FC *)this)->unk6C_0) {
                chkingjinjo_stopCamera(this);
            }
            func_80102424(this, flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) ? 9 : 3);
            break;
    }
}

void chkingjinjo_handleDialog(Actor *actor, subaddiedialog_UnkStruct0 *dialog) {
    s32 ret = _subaddiedialog_tryStartConfiguredDialog(actor, (s32)actor->position, (s32 *)dialog);

    if (ret != 0 && ret != 0x1208) {
        chkingjinjo_updateDialogCamera(actor, 3, 0);
    }
}

void chkingjinjo_setCameraPosition(Actor *actor) {
    f32 position[3];

    if (actor_getAnimIndex(actor) == 0x3A9) {
        ml_vec3f_copy(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], -50.0f);
        _gcdialogcamera_setScaledView(D_808012A0_chkingjinjo, actor->scale);
        _gcdialogcamera_setFocusPosition(position);
        _gcdialogcamera_setFocusRotation(actor->rotation);
        return;
    }
    _gcdialogcamera_setScaledView(D_808012B0_chkingjinjo, actor->scale);
    _gcdialogcamera_setFocusPosition(actor->position);
    _gcdialogcamera_setFocusRotation(actor->rotation);
}

s32 chkingjinjo_updateDialogStateCamera(Actor *actor, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if (actor->unk6C_0 != 2) {
            chkingjinjo_updateDialogCamera(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chkingjinjo_stopCamera(Actor *this) {
    if (this->unk6C_0) {
        _capod_entrypoint_3(0);
        this->unk6C_0 = 0;
    }
}

void chkingjinjo_updateDialogCamera(Actor *this, s32 arg1, s32 arg2) {
    switch (((Struct_chkingjinjo_C60 *)this)->unk6C_0) {
        case 0:
            _capod_entrypoint_2(this->marker, 0x17, 0);
        case 1:
            _capod_entrypoint_8(1);
            ((Struct_chkingjinjo_C60 *)this)->unk6C_0 = 2;
            chkingjinjo_setCameraPosition(this);
            _gcdialogcamera_updatePlayerCamera();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chkingjinjo_switchCamera(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_t6;

    temp_t6 = (*(s32 *)((s8 *)(arg0) + 0x6C)) & 0x1FF;
    switch (temp_t6) {                              /* irregular */
    case 0:
        _capod_entrypoint_2((*(s32 *)((s8 *)(arg0) + 0)), 0x17, arg2, arg0);
        /* fallthrough */
    case 2:
        (*(u16 *)((s8 *)(arg0) + 0x6E)) = (u16) (((*(u16 *)((s8 *)(arg0) + 0x6E)) & 0xFE00) | 1);
        /* fallthrough */
    case 1:
        _capod_entrypoint_6((*(s32 *)((s8 *)(arg0) + 0)), arg1, arg2, arg0);
        return;
    }
}

void chkingjinjo_actor147_init(Struct_ch_kingjinjo_func_80800D80_chkingjinjo_arg0 *arg0) {
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        ((Actor *)(arg0))->unk64_19 = 1;
        arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 1);
        return;
    }
    if ((flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) != 0) && (flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1) == 0)) {
        arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 1);
        return;
    }
    if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED) != 0) {
        func_80102424(arg0, 2);
        arg0->unk65 = (u8) (arg0->unk65 & 0xFFF7);
        arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 2);
        return;
    }
    ((Actor *)(arg0))->unk64_19 = 1;
    arg0->unk6E = (u16) ((arg0->unk6E & 0xFE00) | 1);
}

void chkingjinjo_actor147_update(Actor *this) {
    f32 sp34[3];
    f32 sp28[3];

    if (this->unk70_10 == 1 && this->unk64_19) {
        _subaddieaudioquick_playAtAnimTimes(this, this->position, D_808012C0_chkingjinjo, D_808012E8_chkingjinjo);
        _subaddieaudioquick_playAtAnimTimes(this, this->position, D_808012D0_chkingjinjo, D_808012F8_chkingjinjo);
        _subaddieaudioquick_playAtAnimTimes(this, this->position, D_808012DC_chkingjinjo, D_80801304_chkingjinjo);
    }
    ml_vec3f_assign_value(sp34, -280.0f, 0.0f, -250.0f);
    ml_vec3f_assign_value(sp28, 170.0f, 400.0f, 80.0f);
    ml_vec3f_apply_scale(sp34, this->scale);
    ml_vec3f_apply_scale(sp28, this->scale);
    ml_vec3f_add(sp34, this->position);
    ml_vec3f_add(sp28, this->position);
    _sudeflect_updateBoxCollisions(sp34, sp28, 10);
}

s32 chkingjinjo_actor147_eventHandler(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void chkingjinjo_actor147_draw(Struct_ch_kingjinjo_func_80800F74_chkingjinjo_arg0 *arg0, s32 arg1) {
    modelRender_setAppendageVisibility(3, arg0->unk6C & 0x1FF);
    modelRender_setAppendageVisibility(4, (u32) (arg0->unk64 << 0xC) >> 0x1F);
    func_80101870(arg0, arg1);
}
