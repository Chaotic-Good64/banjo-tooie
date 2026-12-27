#include "common.h"
#include "gameflags.h"
#include "core2/1EB5980.h"
#include "core2/1ED8C80.h"
#include "su/baddieaudioquick.h"

typedef struct {
    s16 unk0[3];
    s16 unk6[3];
    f32 unkC;
    u8 unk10[0x1C];
    u8 unk2C[1];
} Struct_chcablecar_mem;

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E;
} Struct_chcablecar_init_a;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chcablecar_eh_arg2;

void _mlwave_update(void *);
f32 _mlwave_getWaveValue(void *, f32, f32);
void _susubgame_stopCameras(Actor *, void *);
void actor_unlockModelAsset(Actor *);
void _mlwave_init(void *, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 actor_preDraw(Actor *);
void modelRender_setAlpha(s32, s32);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
void _susubgame_switchPlayersToFixedCamera(Actor *, void *, s32, s32, s32);
void actor_lockModelAsset(Actor *);
void video_setFrameInterval(s32);
s32 character_canStartAction(u32, u32, s32);
TransformationId character_getTransform(s32);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
s32 character_isInFirstPersonCamera(s32);
s32 character_isStable(s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 controller_getButtonFrames(u8, s32);
s32 character_pushOutOfSphere(s32, f32 *, f32, f32);

void chcablecar_drawFade(Actor *arg0);
void chcablecar_updateWavePitch(Actor *arg0);
void chcablecar_playWaveSounds(Actor* arg0);
void chcablecar_updateLoopSound(Actor *arg0);
s32 chcablecar_setTravelProgress(Actor *arg0, f32 arg1);
void chcablecar_startTravelState(Actor *arg0, u32 arg1, s32 arg2);
void chcablecar_warpPlayer(Actor *arg0);
void chcablecar_stopTravelState(Actor *arg0, s32 arg1);
void chcablecar_setEventState(Actor *arg0, s32 arg1, s32 arg2);
s32 chcablecar_isPlayerReady(Actor *this);
void chcablecar_updateLinkedActor(Actor *this, s32 arg1);
void chcablecar_spawnLinkedActor(Actor *arg0);

void chcablecar_update(Actor *this);
void chcablecar_init(Actor *this);
s32 chcablecar_eventHandler(Actor *this, s32 arg1, Struct_chcablecar_eh_arg2 arg2);
extern u8 D_8011A248[];
void _chswitch_update(Actor *);
void chcablecar_actor33F_init(s32 arg0);
s32 _chswitch_actor33F_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800EB0_chcablecar = {
    /*0x0*/ 0x2A5,
    /*0x2*/ 0x33E,
    /*0x4*/ 0x77D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcablecar_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4C00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x44,
    /*0x32*/ 0,
    /*0x34*/ chcablecar_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4402,
    /*0x40*/ chcablecar_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800EF8_chcablecar = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x33F,
    /*0x4*/ 0x77F,
    /*0x6*/ 1,
    /*0x8*/ D_8011A248,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x480C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcablecar_actor33F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2802,
    /*0x40*/ _chswitch_actor33F_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800F40_chcablecar[3] = { 0.35f, 0.85f, -1.0f };
s16 D_80800F4C_chcablecar[6] = { 0x0013, 0x051B, 0x000D, 0x00D9, 0x0126, 0x0000 };
s16 D_80800F58_chcablecar[8] = { 0x0013, 0x04A1, 0x0016, 0x4650, 0x000D, 0x00E6, 0x0100, 0x0000 };
s16 D_80800F68_chcablecar[8] = { 0x0013, 0x04BF, 0x000A, 0x00E6, 0x0001, 0x03E8, 0x1194, 0x0000 };

ActorData* chcablecar_actor33E_getActorData()
{
    return &D_80800EB0_chcablecar;
}

ActorData* chcablecar_actor33F_getActorData()
{
    return &D_80800EF8_chcablecar;
}

void chcablecar_update(Actor *this) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(this, 0);
    f32 delta = time_getDelta();
    s32 isMoving = FALSE;
    f32 sp30[3];
    f32 sp24[3];

    chcablecar_updateWavePitch(this);
    chcablecar_updateLoopSound(this);
    switch (this->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0D4_UNK)) {
                chcablecar_startTravelState(this, 1, 4);
            }
            chcablecar_playWaveSounds(this);
            break;
        case 2:
            if (chcablecar_isPlayerReady(this)) {
                chcablecar_startTravelState(this, 2, 5);
            }
            chcablecar_playWaveSounds(this);
            break;
        case 3:
            if (!this->marker->unk28_12) {
                player_getCachedCoords(sp30);
                ml_vec3f_copy(sp24, this->position);
                sp24[1] -= 400.0f;
                if (ml_vec3f_distance_sq(sp24, sp30) > 3062500.0f) {
                    flag_setValueFalse(FLAG2_67E_UNK);
                    func_80101FDC(this, 6);
                }
            } else if (chcablecar_isPlayerReady(this)) {
                chcablecar_startTravelState(this, 4, 4);
            }
            chcablecar_playWaveSounds(this);
            break;
        case 4:
            isMoving = TRUE;
            if (chcablecar_setTravelProgress(this, mem->unkC - delta * 0.045f)) {
                _susubgame_stopCameras(this, mem->unk2C);
                flag_setValueFalse(FLAG2_67E_UNK);
                chcablecar_stopTravelState(this, 2);
            }
            break;
        case 5:
            isMoving = TRUE;
            if (chcablecar_setTravelProgress(this, mem->unkC + delta * 0.045f)) {
                _susubgame_stopCameras(this, mem->unk2C);
                flag_setValueTrue(FLAG2_67E_UNK);
                chcablecar_stopTravelState(this, 3);
                _subaddieDll_entrypoint_4(this, 1);
            }
            break;
        case 6:
            isMoving = TRUE;
            if (chcablecar_setTravelProgress(this, mem->unkC - delta * 0.045f)) {
                _subaddieDll_entrypoint_4(this, 0);
                func_80101FDC(this, 2);
            }
            break;
        case 7:
            chcablecar_playWaveSounds(this);
            break;
    }
    chcablecar_updateLinkedActor(this, isMoving);
    chcablecar_warpPlayer(this);
    this->marker->unk28_12 = FALSE;
}

void chcablecar_init(Actor *this) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(this, 0);
    s32 sp20;
    s32 flag;

    _susubgame_init(this, mem->unk2C, 0);
    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        actor_disableMarkerCollision(this);
        ((Struct_chcablecar_init_a *)this)->unk7E &= ~0x40;
    }
    ml_vec3f_to_vec3s(mem->unk0, this->position);
    ml_vec3s_assign_value(mem->unk6, -0x206C, 0xA73, 0);
    this->actorData[4] = 0;
    sp20 = flag_getValue(FLAG2_67E_UNK);
    flag = flag_getValue(FLAG_0D4_UNK);
    if (!sp20 && flag) {
        mem->unkC = 0.0f;
        chcablecar_setTravelProgress(this, mem->unkC);
        func_80101FDC(this, 2);
    } else if (sp20) {
        mem->unkC = 1.0f;
        chcablecar_setTravelProgress(this, mem->unkC);
        func_80101FDC(this, 3);
        _subaddieDll_entrypoint_4(this, 1);
    } else {
        mem->unkC = 0.1f;
        chcablecar_setTravelProgress(this, mem->unkC);
    }
    _mlwave_init(mem->unk10, 100.0f, 15.0f);
}

s32 chcablecar_eventHandler(Actor *this, s32 arg1, Struct_chcablecar_eh_arg2 arg2) {
    switch (arg1) {
        case 0x3D:
            chcablecar_spawnLinkedActor(this);
            return 1;
        case 0x2E:
            chcablecar_setEventState(this, arg2.unk0, arg2.unk2);
            return 1;
        case 0x1F:
            chcablecar_drawFade(this);
            return 1;
        case 0x95:
            if (map_getCurrent() == 0xD6) {
                func_80108B04(this, 0);
                return 1;
            }
            break;
        case 0x91:
            this->marker->unk28_12 = TRUE;
            break;
        default:
            return 0;
    }
    return 1;
}

void chcablecar_drawFade(Actor *arg0) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 alpha;
    if (mem->unkC < 0.4f) {
        alpha = 0;
    } else if (mem->unkC > 0.6f) {
        alpha = 0xFF;
    } else {
        alpha = ml_map_f(mem->unkC, 0.4f, 0.6f, 0.0f, 255.0f);
    }
    actor_preDraw(arg0);
    modelRender_setAlpha(alpha, 0xFF);
}

void chcablecar_updateWavePitch(Actor *arg0) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(arg0, 0);
    void *wave = mem->unk10;

    _mlwave_update(wave);
    arg0->rotation[0] = _mlwave_getWaveValue(wave, -5.0f, 5.0f);
}

void chcablecar_playWaveSounds(Actor* arg0) {
    void* temp_a0;
    Struct_chcablecar_mem* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_a0 = temp_v0->unk10;
    if (temp_v0->unkC < 0.5f) {
        if ((_mlwave_isCrossingAny(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80800F4C_chcablecar);
        }
    } else if ((_mlwave_isCrossingAny(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
        _subaddieaudioquick_playSound(arg0, arg0->position, D_80800F58_chcablecar);
    }
}

void chcablecar_updateLoopSound(Actor *arg0) {
    s32 isMoving;

    switch (arg0->unk70_10) {
        case 4:
        case 5:
        case 6:
            isMoving = TRUE;
            break;
        default:
            isMoving = FALSE;
            break;
    }
    if (isMoving || (!isMoving && arg0->unk5F)) {
        _subaddieaudioloop_update(arg0, arg0->position, isMoving, (u32 *)D_80800F68_chcablecar);
    }
}

s32 chcablecar_setTravelProgress(Actor *arg0, f32 arg1) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 isClamped = FALSE;
    f32 sp2C[3];
    f32 sp20[3];

    if (arg1 < 0.0f) {
        arg1 = 0.0f;
        isClamped = TRUE;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
        isClamped = TRUE;
    }
    ml_vec3s_to_vec3f(sp2C, mem->unk6);
    ml_vec3s_to_vec3f(sp20, mem->unk0);
    ml_vec3f_interpolate(arg0->position, sp20, sp2C, arg1);
    mem->unkC = arg1;
    return isClamped;
}

void chcablecar_startTravelState(Actor *arg0, u32 arg1, s32 arg2) {
    Struct_chcablecar_mem *mem;
    s32 sp28;
    void *unused = &arg1;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddieDll_entrypoint_4(arg0, 1);
    marker_loadModel(arg0->marker);
    actor_lockModelAsset(arg0);
    if (arg1 == 2 && flag_getAndSetValue(FLAG_0BF_UNK, 1)) {
        arg1 = 3;
    }
    switch (arg1) {
        case 3:
            _susubgame_switchPlayersToFixedCamera(arg0, mem->unk2C, 0x2F, 0x10010, 0);
            break;
        case 4:
            _susubgame_switchPlayersToFixedCamera(arg0, mem->unk2C, 0x2E, 0x10010, 0);
            break;
        default:
            sp28 = (arg1 == 1) ? 0x1D : 0x21;
            video_setFrameInterval(3);
            arg0->marker->unk28_13 = TRUE;
            _susubgame_switchPlayerToUcam(arg0, mem->unk2C, sp28, 0x10070, 0);
            break;
    }
    arg0->actorData[4] = arg1;
    func_80101FDC(arg0, arg2);
}

void chcablecar_warpPlayer(Actor *arg0) {
    Struct_chcablecar_mem *mem = actor_getAdditionalMem(arg0, 0);
    s32 character = character_getActiveIndex();

    switch (arg0->actorData[4]) {
        case 3:
            if (mem->unkC > 0.15f && !arg0->unk64_19) {
                f32 sp54[3];
                f32 sp48[3];

                chcablecar_setTravelProgress(arg0, 0.85f);
                arg0->unk64_19 = TRUE;
                _susubgame_switchPlayersToFixedCamera(arg0, mem->unk2C, 0x2E, 0x12010, 0);
                ml_vec3f_assign_value(sp54, -80.0f, -425.0f, 0);
                ml_vec3f_add(sp54, arg0->position);
                character_warpToPosition(character, sp54);
                ml_vec3f_assign_value(sp48, 0, 270.0f, 0.0f);
                character_setIdealRotation(character, sp48);
            }
            break;
        case 4:
            if (mem->unkC < 0.85f && !arg0->unk64_19) {
                f32 sp3C[3];
                f32 sp30[3];

                chcablecar_setTravelProgress(arg0, 0.15f);
                arg0->unk64_19 = TRUE;
                _susubgame_switchPlayersToFixedCamera(arg0, mem->unk2C, 0x2F, 0x12010, 0);
                ml_vec3f_assign_value(sp3C, 60.0f, -425.0f, 0.0f);
                ml_vec3f_add(sp3C, arg0->position);
                character_warpToPosition(character, sp3C);
                ml_vec3f_assign_value(sp30, 0, 90.0f, 0);
                character_setIdealRotation(character, sp30);
            }
            break;
    }
}

void chcablecar_stopTravelState(Actor *arg0, s32 arg1) {
    _subaddieDll_entrypoint_4(arg0, 0);
    actor_unlockModelAsset(arg0);
    func_80101FDC(arg0, arg1);
    if (arg0->marker->unk28_13) {
        video_setFrameInterval(2);
        arg0->marker->unk28_13 = FALSE;
    }
    arg0->actorData[4] = 0;
    arg0->unk64_19 = FALSE;
}

void chcablecar_setEventState(Actor *arg0, s32 arg1, s32 arg2) {
    if (flag_getValue(FLAG2_67E_UNK) == 0) {
        func_80101FDC(arg0, 2U);
        return;
    }
    func_80101FDC(arg0, 3U);
    _subaddieDll_entrypoint_4(arg0, 1U);
}

s32 chcablecar_isPlayerReady(Actor *this) {
    s32 ch;

    ch = character_getActiveIndex();
    if (!func_800F6438(ch) || !this->marker->unk28_12 || !character_isStable(ch)) {
        return FALSE;
    }
    if (!flag_getValue(FLAG2_67F_UNK)) {
        _subaddiedialog_show(this->marker, 0x10BA, 0xE, NULL, 0x22);
        func_80101FDC(this, 7);
        flag_setValueTrue(FLAG2_67F_UNK);
        return FALSE;
    }
    if (controller_getButtonFrames(0, 1) != 1) {
        return FALSE;
    }
    if (character_isInFirstPersonCamera(ch)) {
        return FALSE;
    }
    if (!character_canStartAction(ch, -1, 0)) {
        return FALSE;
    }
    if (character_getTransform(ch) != 1) {
        _subaddiedialog_show(this->marker, 0x10B9, 0xF, NULL, 0x22);
        func_80101FDC(this, 7);
        return FALSE;
    }
    return TRUE;
}

void chcablecar_updateLinkedActor(Actor *this, s32 arg1) {
    Actor *other;
    s32 character;

    if (this->unk3C != NULL) {
        character = character_getActiveIndex();
        other = actorList_getFromMarker(this->unk3C);
        other->rotation[0] = this->rotation[0];
        ml_vec3f_copy(other->position, this->position);
        actor_updateMarkerTransform(other);
        _subaddieDll_entrypoint_4(other, this->unk7C);
        if (character_inLedgeState(character) && character_pushOutOfSphere(character, other->position, 0.0f, 80.0f) && arg1) {
            character_interruptWithMarker(character, 0xA, other->marker);
        }
    }
}

void chcablecar_spawnLinkedActor(Actor *arg0) {
    Actor *temp_v0;

    temp_v0 = actor_spawnChild(0x33F, &arg0);
    actor_setScale(temp_v0, arg0->scale);
    _subaddieDll_entrypoint_4(temp_v0, (u32) arg0->unk7C);
    temp_v0->rotation[0] = arg0->rotation[0];
    arg0->unk3C = temp_v0->marker;
}

void chcablecar_actor33F_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_0D4_UNK);
    _chswitch_entrypoint_9(arg0);
}
