#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "core1/1E2B200.h"
#include "core2/1E691A0.h"
#include "core2/1E93440.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieskeleton.h"
#include "su/deflect.h"
#include "su/expression.h"
#include "su/subgame.h"

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
    s16 x[15];
    s16 z[15];
    u8 count;
    u8 id[15];
    u8 rot[15];
    u8 unk67;
    u8 unk68;
    u8 pad69;
    s16 unk6A;
    u8 subgame[4]; // state of _susubgame, size not known
} Struct_chamazongoldhordeofficial_mem;

f32 character_getCoordVertical(s32);
void actor_setIdealYaw(Actor *, f32);
void actor_setCollisionScale(Actor *, f32);
void player_easeActorYawToward(Actor *);
f32 time_getDelta(void);
Prop *_gccubesearch_findByActorIdAtPosition(s32, s32, f32 *);
void _subaddieDll_getPropBounds(s32, void *);
void _subaddieDll_setRandomBounds(void *, s16 *);
void chamazongoldhordeofficial_setPropPosition(Actor *);
void chamazongoldhordeofficial_spawnFootstepParticles(Actor *);
int chamazongoldhordeofficial_hasRequiredProp(void);
s32 chamazongoldhordeofficial_updateDialogue(Actor *);
void chamazongoldhordeofficial_handleDialogueEvent(Actor *, s32, s32);
void chamazongoldhordeofficial_chooseNextTarget(Actor *, s32);
void chamazongoldhordeofficial_resetTarget(Actor *);
void chamazongoldhordeofficial_playMovementSound(Actor *);
void chamazongoldhordeofficial_playActionSounds(Actor *);
int chamazongoldhordeofficial_moveToTarget(Actor *, s32, s32);
void chamazongoldhordeofficial_spawnRequiredProp(Actor *);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chamazongoldhordeofficial_Anim;

void chamazongoldhordeofficial_update(Actor *arg0);
void chamazongoldhordeofficial_free(Actor *arg0);
void chamazongoldhordeofficial_init(Actor *this);
s32 chamazongoldhordeofficial_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

f32 D_808011C0_chamazongoldhordeofficial[4] = { 230.0f, 150.0f, 100.0f, 100.0f };
u32 D_808011D0_chamazongoldhordeofficial[4] = { 0x001304BC, 0x000D00D9, 0x01260016, 0x3A980000 };

Struct_chamazongoldhordeofficial_Anim D_808011E0_chamazongoldhordeofficial[12] = {
    { 0.0f, 0, 0 },
    { 0.6f, 0x1B4, 1 },
    { 0.6f, 0x1B4, 1 },
    { 0.6f, 0x1B4, 1 },
    { 7.0f, 0x1B5, 2 },
    { 0.6f, 0x1B4, 1 },
    { 3.0f, 0x1B6, 1 },
    { 6.1f, 0x3E3, 1 },
    { 0.7f, 0x1D6, 1 },
    { 6.1f, 0x3E3, 1 },
    { 6.1f, 0x3E3, 1 },
    { 6.1f, 0x3E3, 1 },
};

ActorData D_80801240_chamazongoldhordeofficial = {
    /*0x0*/ 0x15E,
    /*0x2*/ 0x115,
    /*0x4*/ 0x66B,
    /*0x6*/ 2,
    /*0x8*/ D_808011E0_chamazongoldhordeofficial,
    /*0xC*/ chamazongoldhordeofficial_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x160,
    /*0x28*/ chamazongoldhordeofficial_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x84,
    /*0x32*/ 0,
    /*0x34*/ chamazongoldhordeofficial_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x82,
    /*0x40*/ chamazongoldhordeofficial_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801288_chamazongoldhordeofficial[3] = { 0x001304B8, 0x00167FF8, 0x00000000 };
u32 D_80801294_chamazongoldhordeofficial[3] = { 0x001304B9, 0x00167FF8, 0x00000000 };
f32 D_808012A0_chamazongoldhordeofficial[7] = { 0.3f, 0.368f, 0.444f, 0.52f, 0.6f, 0.67f, -1.0f };
f32 D_808012BC_chamazongoldhordeofficial[5] = { 0.365f, 0.45f, 0.535f, 0.62f, -1.0f };
s16 D_808012D0_chamazongoldhordeofficial[6] = { 4, 5, 4, 5, 4, 5 };
f32 D_808012DC_chamazongoldhordeofficial[6] = { 0.33f, 0.4f, 0.478f, 0.55f, 0.63f, 0.7f };
s16 D_808012F4_chamazongoldhordeofficial[4] = { 0x065A, 0x065B, 0x065C, 0xFFFF };

s32 D_808012FC_chamazongoldhordeofficial[10] = {
    0x0210001B, 0xF7CCF7CC, 0x002A0300, 0x03000300, 0x03000015, 0x00020002, 0x00070002, 0x00050000,
    0x00040099, 0x00000000,
};

subaddiedialog_UnkStruct0 D_80801324_chamazongoldhordeofficial = { 0, 500, 0, 0xF2F, 513, 0xF58, 0, 49, 0, 12, 0, 0, 7 };
subaddiedialog_UnkStruct0 D_80801340_chamazongoldhordeofficial = { 90, 500, 0, 0xF2E, 513, 0x1208, 0, 49, 0, 12, 0, 0, 0 };
f32 D_8080135C_chamazongoldhordeofficial[3] = { 0.42f, 0.92f, -1.0f };
f32 D_80801368_chamazongoldhordeofficial[6] = { 0.2f, 0.34f, 0.48f, 0.64f, 0.8f, -1.0f };
s32 D_80801380_chamazongoldhordeofficial[4] = { 0x00130612, 0x000D010C, 0x01260000, 0x00000000 };

ActorData* chamazongoldhordeofficial_getActorData()
{
    return &D_80801240_chamazongoldhordeofficial;
}

void chamazongoldhordeofficial_init(Actor *this) {
    Prop *props[15];
    Struct_chamazongoldhordeofficial_mem *local;
    s32 i;

    local = (Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(this, 0);
    actor_setCollisionScale(this, 0.65f);
    _subaddieDll_getPropBounds(0x125, local);
    local->unk8 = -999;
    local->unk6A = 1;
    local->count = _gccubesearch_findPropsByActorId(0x122, props, 15);
    for (i = 0; i < local->count; i++) {
        local->x[i] = props[i]->position[0];
        local->z[i] = props[i]->position[2];
        local->id[i] = props[i]->unk6_7;
        local->rot[i] = props[i]->FlagOrRotation >> 1;
    }
    chamazongoldhordeofficial_chooseNextTarget(this, -1);
    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(0x127, this->position), this->actorDataf);
    _susubgame_init(this, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(this, 0))->subgame, 0);
    _susubgame_setViewBounds(((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(this, 0))->subgame, D_808011C0_chamazongoldhordeofficial);
}

void chamazongoldhordeofficial_update(Actor *arg0) {
    Struct_chamazongoldhordeofficial_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_update(actor_getAdditionalMem(arg0, 1), arg0->marker, 0);
    _sudeflect_updateSphereCollisions(arg0->position, 150.0f, 150.0f, 0xA);
    switch (arg0->unk70_10) {
        case 1:
            chamazongoldhordeofficial_playMovementSound(arg0);
            if (mem->unk8 == -999) {
                _subaddieDll_setRandomBounds(mem, &mem->unk8);
            }
            if (chamazongoldhordeofficial_moveToTarget(arg0, mem->unk8, mem->unkA)) {
                chamazongoldhordeofficial_resetTarget(arg0);
            }
            chamazongoldhordeofficial_updateDialogue(arg0);
            break;
        case 2:
            chamazongoldhordeofficial_playMovementSound(arg0);
            if (chamazongoldhordeofficial_moveToTarget(arg0, mem->x[mem->unk67], mem->z[mem->unk67])) {
                func_80102424(arg0, 3);
            }
            chamazongoldhordeofficial_updateDialogue(arg0);
            break;
        case 3:
            chamazongoldhordeofficial_playMovementSound(arg0);
            actor_setIdealYaw(arg0, mem->rot[mem->unk67] * 2);
            actor_turnToIdealYaw(arg0, time_getDelta() * 180.0f);
            if (actor_isNearIdealYaw(arg0, 10.0f)) {
                func_80102424(arg0, 4);
            }
            chamazongoldhordeofficial_updateDialogue(arg0);
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80801288_chamazongoldhordeofficial, D_808012A0_chamazongoldhordeofficial);
            _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80801294_chamazongoldhordeofficial, D_808012BC_chamazongoldhordeofficial);
            chamazongoldhordeofficial_spawnFootstepParticles(arg0);
            if (actor_isAnimStopped(arg0)) {
                func_80102424(arg0, 5);
            }
            chamazongoldhordeofficial_updateDialogue(arg0);
            break;
        case 5:
            chamazongoldhordeofficial_playMovementSound(arg0);
            actor_setIdealYaw(arg0, mem->rot[mem->unk67] * 2 + mem->unk6A * 120);
            actor_turnToIdealYaw(arg0, time_getDelta() * 630.0f);
            if (actor_isNearIdealYaw(arg0, 10.0f)) {
                if (mem->unk6A == 1) {
                    mem->unk6A = -1;
                } else {
                    mem->unk6A = 1;
                }
                func_80102424(arg0, 1);
            }
            chamazongoldhordeofficial_updateDialogue(arg0);
            break;
        case 6:
            chamazongoldhordeofficial_updateDialogue(arg0);
            chamazongoldhordeofficial_playActionSounds(arg0);
            break;
        case 7:
            player_easeActorYawToward(arg0);
            break;
        case 9:
            player_easeActorYawToward(arg0);
            break;
        case 10: {
            s32 charIndex;
            f32 sp3C[3];

            charIndex = character_getActiveIndex();
            player_easeActorYawToward(arg0);
            if (!arg0->unk64_19 && character_getCoordVertical(charIndex) < 10.0f && character_getFloorSurfaceType(charIndex) != 0x12 && character_includedInTransformMask(charIndex, ALLOW_BK)) {
                ml_vec3f_getVecFromYaw(sp3C, func_8010CD28(arg0), 400.0f);
                ml_vec3f_add(sp3C, arg0->position);
                activePlayer_resetDrone();
                activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
                func_8008F8D8(1);
                activePlayer_droneToPositionAtSpeed(sp3C, 300.0f);
                _susubgame_switchPlayerToUcam(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame, 0x12, 0x60, 0);
                func_80102424(arg0, 7);
                arg0->unk64_19 = TRUE;
            }
            break;
        }
        case 11: {
            f32 sp30[3];

            player_easeActorYawToward(arg0);
            chamazongoldhordeofficial_playActionSounds(arg0);
            func_800902E4(arg0->position, 500.0f, 0x1D9, &arg0);
            if (activePlayer_getHeldProp() == 0x1D9 && activePlayer_tryThrowHeldProp()) {
                ml_vec3f_getVecFromYaw(sp30, func_8010CD28(arg0), 200.0f);
                ml_vec3f_add(sp30, arg0->position);
                func_80090768(sp30);
                flag_setValueTrue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned);
                _subaddiedialog_show(arg0->marker, 0xF2D, 0xE, arg0->position, 0x31);
                func_80102424(arg0, 6);
            }
            break;
        }
    }
}

void chamazongoldhordeofficial_free(Actor *arg0) {
    _suexpression_free(arg0, 1);
    if (_susubgame_getState(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame) != 0) {
        _susubgame_stopCameras(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame);
    }
}

void chamazongoldhordeofficial_setPropPosition(Actor *arg0) {
    Prop *prop;

    prop = _gccubesearch_findByActorIdAtPosition(arg0->unk6C_9, arg0->unk6C_21, arg0->position);
    _nodeprop_getPosition(prop, arg0->position);
    arg0->rotation[1] = _gspropctrl_entrypoint_12((s32)prop);
}

s32 chamazongoldhordeofficial_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3D:
            chamazongoldhordeofficial_spawnRequiredProp(arg0);
            break;
        case 0x2E:
            chamazongoldhordeofficial_handleDialogueEvent(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xB:
            if (arg2 == 4) {
                _capod_entrypoint_14();
                _glcutDll_startCutscene(0x119, 0x34);
                return 4;
            }
            return 3;
        case 0x52: {
            f32 sp3C[3];

            ml_vec3f_assign_value(sp3C, 0.0f, func_8010CD28(arg0), 0.0f);
            _gcdialogcamera_setScaledView(D_808011C0_chamazongoldhordeofficial, arg0->scale);
            _gcdialogcamera_setFocusRotation(sp3C);
            break;
        }
        case 0x57:
            return _susubgame_handleDialogCamera(arg0, (s32)((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            _suexpression_initActorData(arg0, 1, 0x31);
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1), 80.0f, 10.0f);
            if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned) || _glcutDll_isSpecialCutsceneActive()) {
                func_80102424(arg0, 6);
                if (!_glcutDll_isSpecialCutsceneActive()) {
                    func_80108B04(arg0, 0);
                }
                if (!flag_getValue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top) && !_glcutDll_isSpecialCutsceneActive()) {
                    _susubgame_setPlayerViews(arg0, (s32)((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame, 3, 1, 0x2000);
                    _subaddiedialog_show(arg0->marker, 0xF59, 0xE, arg0->position, 0x31);
                }
            } else if (chamazongoldhordeofficial_hasRequiredProp() && activePlayer_getTransformation() == 1) {
                chamazongoldhordeofficial_setPropPosition(arg0);
                func_80102424(arg0, 0xA);
            } else if (map_getReturnMap() == 1 && !flag_getValue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top) && activePlayer_getTransformation() == 1) {
                f32 sp30[3];

                chamazongoldhordeofficial_setPropPosition(arg0);
                ml_vec3f_getVecFromYaw(sp30, arg0->rotation[1], 300.0f);
                ml_vec3f_add(sp30, arg0->position);
                activePlayer_resetDrone();
                activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
                func_8008F8D8(1);
                activePlayer_droneToPositionAtSpeed(sp30, 300.0f);
                _susubgame_switchPlayerToUcam(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame, 0xF, 0x60, 0);
                func_80102424(arg0, 9);
            } else {
                chamazongoldhordeofficial_resetTarget(arg0);
            }
            break;
        case 0x32:
            activePlayer_checkInterrupt(0x8D);
            if (arg0->unk70_10 == 9) {
                _subaddiedialog_show(arg0->marker, 0xF0D, 0xE, arg0->position, 0x31);
            } else {
                func_80102424(arg0, 0xB);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chamazongoldhordeofficial_spawnFootstepParticles(Actor *arg0) {
    f32 yaw[2];
    f32 sp54[3];
    u32 i;
    s32 emitter;

    if (arg0->unk7C_12) {
        for (i = 0; i < 6; i++) {
            if (actor_isAnimAt(arg0, D_808012DC_chamazongoldhordeofficial[i])) {
                _subaddieskeleton_tryGetReferencePosition(arg0->marker, D_808012D0_chamazongoldhordeofficial[i], sp54);
                yaw[0] = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f - 45.0f);
                yaw[1] = ml_normalizeAngle_f(yaw[0] + 90.0f);
                for (i = 0; D_808012F4_chamazongoldhordeofficial[i] != -1; i++) {
                    emitter = func_800BABB8(0, sp54, NULL, 1.0f, D_808012FC_chamazongoldhordeofficial);
                    particleEmitter_setSphericalVelocityRange((unkStruct800BA198 *)emitter, 0x118, yaw[0], 0x258, 0x140, yaw[1], 0x320);
                    func_800BA670((unkStruct800BA198 *)emitter, D_808012F4_chamazongoldhordeofficial[i]);
                    particleEmitter_emitN(emitter, 2);
                }
                break;
            }
        }
    }
}

int chamazongoldhordeofficial_hasRequiredProp(void) {
    return character_getInventByProp(character_getActiveIndex(), 0x1D9) || activePlayer_getHeldProp() == 0x1D9;
}

s32 chamazongoldhordeofficial_updateDialogue(Actor *arg0) {
    if (character_getFloorSurfaceType(character_getActiveIndex()) == 0x12) {
        return 0;
    }
    if (flag_getValue(FLAG_05A_PHYSICAL_MT_GoldRelicReturned) != 0) {
        return _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_80801340_chamazongoldhordeofficial);
    }
    return _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_80801324_chamazongoldhordeofficial);
}

void chamazongoldhordeofficial_handleDialogueEvent(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xF2D:
            _susubgame_stopCameras(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame);
            collectable_spawnItem(5, 1, NULL, 1, NULL);
            _capod_entrypoint_13(arg0->marker, NULL, 4, 0x2830);
            break;
        case 0xF0D:
        case 0xF59:
            _susubgame_stopCameras(arg0, ((Struct_chamazongoldhordeofficial_mem *)actor_getAdditionalMem(arg0, 0))->subgame);
            flag_setValueTrue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top);
            _glcutDll_startCutscene(0xB8, 0xD);
            break;
        default:
            chamazongoldhordeofficial_resetTarget(arg0);
            break;
        case 0xF2E:
            break;
    }
}

void chamazongoldhordeofficial_chooseNextTarget(Actor *arg0, s32 arg1) {
    Struct_chamazongoldhordeofficial_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    do {
        mem->unk67 = rand_iBounded(0, mem->count - 1);
    } while (arg1 == mem->unk67);
    arg0->actorDataf[3] = 700.0f;
}

void chamazongoldhordeofficial_resetTarget(Actor *arg0) {
    Struct_chamazongoldhordeofficial_mem *sp1C;
    Struct_chamazongoldhordeofficial_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    sp1C = temp_v0;
    chamazongoldhordeofficial_chooseNextTarget(arg0, temp_v0->unk67);
    func_80102424(arg0, 2);
    sp1C->unk8 = -0x3E7;
}

void chamazongoldhordeofficial_playMovementSound(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_8080135C_chamazongoldhordeofficial);
}

void chamazongoldhordeofficial_playActionSounds(Actor *arg0) {
    Struct_chamazongoldhordeofficial_mem *mem;

    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_80801368_chamazongoldhordeofficial);
    if (actor_isAnimAt(arg0, 0.5f)) {
        mem = actor_getAdditionalMem(arg0, 0);
        mem->unk68++;
        if (mem->unk68 > (_glcutDll_isSpecialCutsceneActive() ? 1 : 5)) {
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80801380_chamazongoldhordeofficial);
            mem->unk68 = 0;
        }
    }
}

int chamazongoldhordeofficial_moveToTarget(Actor *actor, s32 x, s32 z) {
    f32 target[3];
    f32 speed;
    s32 near;

    target[0] = x;
    target[1] = actor->position[1];
    target[2] = z;
    if (ml_vec3f_within_horizontal_distance(actor->position, 200.0f, target)) {
        speed = time_getDelta() * 630.0f;
    } else {
        speed = time_getDelta() * 180.0f;
    }
    actor_setIdealYaw(actor, func_80102D78(actor, target));
    actor_turnToIdealYaw(actor, speed);
    near = ml_vec3f_within_horizontal_distance(actor->position, 80.0f, target);
    if (!near) {
        actor_updateMovement(actor, 0x201005);
    }
    return actor_isNearIdealYaw(actor, 10.0f) && near;
}

void chamazongoldhordeofficial_spawnRequiredProp(Actor *this) {
    f32 v[3];
    Actor *a;

    ml_vec3f_getVecFromYaw(v, this->rotation[1], 200.0f);
    ml_vec3f_add(v, this->position);
    a = func_80108528(0x1D9, v, 0, &this);
    a->rotation[1] = ml_balancedNormalizeAngle_diff_f(this->rotation[1], 180.0f);
}
