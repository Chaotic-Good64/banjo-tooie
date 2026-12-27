#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 duration;
    u16 animId;
    u16 unk6;
} Struct_chfloaty_anim;

void *_chfloaty_getTaxiCallbacks(void);
void _chbaddiesetup_addCallbackWithSixArgs(s32 *, s32, s32, s32, s32, u32, ActorMarker *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
f32 func_80013970(f32);
f32 collision_getFloorHeight(f32 *, f32, f32, s32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
f32 func_8010CD28(Actor *);
f32 mlAbsF(f32);
s32 actor_disableCollision(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
s32 character_includedInTransformMask(s32, s32);
s32 flag_getValue(s32);
s32 taxi_getState(s32);
s32 character_checkInterruptWithMarker(s32, s32, ActorMarker*);
s32 character_checkInterruptWithFloat(s32, s32, f32);
void actor_preDraw(Actor *);
s32 actor_getBoneOverrides(ActorMarker *, u32);
s32 func_80103140(Actor *, u32, u16);
s32 _marker_getCharacterOnTop(ActorMarker*);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiedialog_isPlayerPressingButton(f32 *, s32, s32);
s32 _subaddietaxi_claimRouteAndSaveDestination(Actor*, s32, s32*, s32);
s32 _subaddietaxi_isInteractionAllowed(Actor*, s32);
s32 _subaddietaxi_loadLocation(Actor *, s32);
s32 timer_reachedZero_dupe(f32 *);
u32 character_getActiveIndex(void);
void actorMarker_mark_delete(ActorMarker *);
void flag_setValueTrue(s32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void taxi_setState(s32, s32);
void boneList_addScale(s32, u8, f32, f32, f32, f32);
void character_launchToPosition(u32, f32 *);
void func_80102424(Actor *, s32);
void actor_turnToIdealYawWithEase(Actor *, f32, f32, f32);
void actor_setScale(Actor *, f32);
void actor_clearShadow(Actor*);
void func_80108B04(Actor *, u32);
void actor_setCollisionScale(Actor*, f32);
void actor_disableMarkerCollision(Actor *);
void actor_enableMarkerCollision(Actor *);
void player_pushOutOfActorSphere(Actor *);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void modelRender_setAppendageVisibility(s32, s32);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 graphics_getWeatherEmitter(s32);
void func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_emitN(s32, s32);
s32 main_getFrameCountBits(s32);
void comusic_fadeTrack();
void comusic_stopTrackWhenSilent(s32);
s32 _subaddietaxi_spawn();
void comusic_playTrackNoRestart();
s32 player_getDistanceSqFromActor(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);

void chfloaty_updateTaxiState(Actor *arg0, s32 arg1);
void chfloaty_updateState(Actor *arg0, s32 state);
f32 chfloaty_getLaunchPower(Actor *arg0);
void chfloaty_updateEffects(Actor *arg0, s32 arg1);
void chfloaty_updateMusic(Actor *this);

s32 func_8080000C_chfloaty(s32 arg0, s32 arg1, s32 arg2);
void chfloaty_queueSubgameCallback(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3);
void chfloaty_update(Actor *arg0);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chfloaty_free(Actor *arg0);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfloaty_eventHandler(Actor *this, s32 event, s32 arg2);

void *D_80800E00_chfloaty[2] = {
    func_8080000C_chfloaty,
    chfloaty_queueSubgameCallback,
};

Struct_chfloaty_anim D_80800E08_chfloaty[7] = {
    { 0.0f, 0, 0 },
    { 5.5f, 468, 9 },
    { 0.96f, 469, 74 },
    { 1.8f, 0x426, 9 },
    { 1.8f, 0x426, 9 },
    { 1.8f, 0x426, 9 },
    { 1.8f, 0x426, 9 },
};

s32 D_80800E40_chfloaty[17] = {
    0x001D09E6, 0x001B00C8, 0x015E0016, 0x1000002C, 0x00000000, 0x00000000, 0x00640000, 0x000E0000,
    0x00460027, 0x00000064, 0x000000C8, 0x00220080, 0x00190066, 0x00990015, 0x000F00CC, 0x002B0100,
    0x01000000,
};

f32 D_80800E84_chfloaty[3][3] = {
    { 450.0f, 828.0f, -750.0f },
    { -4750.0f, 5538.0f, -3230.0f },
    { 3800.0f, 7000.0f, 2240.0f },
};

s32 D_80800EA8_chfloaty[18] = {
    0x001D09E6, 0x001BFD44, 0x012C002D, 0x006400C8, 0x000D001E, 0x00161002, 0x00270000, 0x00640000,
    0x00C80022, 0x00000000, 0x004C0099, 0x00150033, 0x00B3002B, 0x00C00100, 0x00040099, 0x00070003,
    0x0031FFF6, 0xFFF60000,
};

ActorData D_80800EF0_chfloaty = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x486,
    /*0x4*/ 0x924,
    /*0x6*/ 1,
    /*0x8*/ D_80800E08_chfloaty,
    /*0xC*/ chfloaty_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x124,
    /*0x28*/ chfloaty_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8600,
    /*0x3E*/ 0x4000,
    /*0x40*/ chfloaty_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void *chfloaty_getTaxiCallbacks(void) {
    return D_80800E00_chfloaty;
}

s32 func_8080000C_chfloaty(s32 arg0, s32 arg1, s32 arg2) {
    return 1;
}

void chfloaty_queueSubgameCallback(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3) {
    void *unused = &arg0;

    _chbaddiesetup_addCallbackWithSixArgs((s32 *)&_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
}

void chfloaty_updateTaxiState(Actor *arg0, s32 arg1) {
    actor_setScale(arg0, 1.0f);
    switch (taxi_getState(arg1)) {
        case 1:
            chfloaty_updateState(arg0, flag_getValue(arg0->unk74_7 + 0x320) ? 4 : 1);
            break;
        case 3:
        case 4:
        case 6:
            chfloaty_updateState(arg0, 6);
            break;
    }
}

void chfloaty_update(Actor *arg0) {
    s32 characterIndex;
    f32 scale;
    f32 stretch1;
    f32 stretch2;
    s32 appendages;
    f32 progress;

    switch (arg0->unk70_10) {
        case 1:
            characterIndex = _marker_getCharacterOnTop(arg0->marker);
            if (characterIndex != -1) {
                character_checkInterruptWithMarker(characterIndex, 0x53, arg0->marker);
            }
            break;
        case 2:
            if (actor_isAnimAt(arg0, 0.47f)) {
                func_80108B04(arg0, 0);
                sfxsource_playPackedAtPosition(0x7FFB5D61, arg0->position, 0x4B000FA);
            }
            if (actor_isAnimStopped(arg0)) {
                actorMarker_mark_delete(arg0->marker);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&arg0->unk50)) {
                if (!flag_getValue(FLAG_340_UNK)) {
                    flag_setValueTrue(FLAG_340_UNK);
                    _subaddiedialog_show(arg0->marker, 0x1431, 0xE, arg0->position, 0x6F);
                }
                chfloaty_updateState(arg0, 4);
            } else {
                scale = ml_map_f(arg0->unk50, 1.5f, 0.0f, 0.01f, 1.0f);
                stretch1 = ml_map_f(arg0->unk50, 1.5f, 0.75f, 0.0f, 1.0f);
                stretch2 = ml_map_f(arg0->unk50, 0.75f, 0.0f, 0.0f, 1.0f);
                scale = mlAbsF(func_80013970(scale * 720.0f) * 0.25f) + scale;
                stretch1 = mlAbsF(func_80013970(stretch1 * 180.0f) * 2.0f) + stretch1;
                stretch2 = mlAbsF(func_80013970(stretch2 * 180.0f) * 2.0f) + stretch2;
                appendages = actor_getBoneOverrides(arg0->marker, 8);
                if (appendages) {
                    boneList_addScale(appendages, 0x2A, -1.0f, stretch1, stretch1, stretch1);
                    boneList_addScale(appendages, 0x2D, -1.0f, stretch2, stretch2, stretch2);
                    boneList_addScale(appendages, 0x30, -1.0f, stretch1, stretch1, stretch1);
                    boneList_addScale(appendages, 0x33, -1.0f, stretch2, stretch2, stretch2);
                    boneList_addScale(appendages, 0x39, -1.0f, stretch1, stretch1, stretch1);
                    boneList_addScale(appendages, 0x3C, -1.0f, stretch2, stretch2, stretch2);
                    boneList_addScale(appendages, 0x3F, -1.0f, stretch1, stretch1, stretch1);
                    boneList_addScale(appendages, 0x36, -1.0f, stretch2, stretch2, stretch2);
                }
                arg0->scale = scale;
            }
            chfloaty_updateEffects(arg0, 1);
            player_pushOutOfActorSphere(arg0);
            break;
        case 4:
            if (character_includedInTransformMask(character_getActiveIndex(), 0xA)) {
                if (!flag_getValue(FLAG2_6DD_UNK) && _subaddiedialog_isPlayerPressingButton(arg0->position, 0x1F4, 0)) {
                    flag_setValueTrue(FLAG2_6DD_UNK);
                    _subaddiedialog_show(arg0->marker, 0x1432, 0xE, arg0->position, 0x6F);
                }
            } else {
                if (!flag_getValue(FLAG2_6DE_UNK) && _subaddiedialog_isPlayerPressingButton(arg0->position, 0x1F4, 0)) {
                    flag_setValueTrue(FLAG2_6DE_UNK);
                    _subaddiedialog_show(arg0->marker, 0x1433, 0xE, arg0->position, 0x6F);
                }
            }
            arg0->unk54 = func_8010CD28(arg0);
            actor_turnToIdealYawWithEase(arg0, 0.1f, 0.5f, 8.0f);
            player_pushOutOfActorSphere(arg0);
            chfloaty_updateEffects(arg0, 1);
            break;
        case 6:
            if (timer_reachedZero_dupe(&arg0->actorDataf[3])) {
                _subaddieDll_entrypoint_4(arg0, 0);
                _subaddietaxi_loadLocation(arg0, arg0->unk74_7 - 0x25);
                chfloaty_updateState(arg0, 4);
            } else if (arg0->actorDataf[3] >= 7.0f) {
                progress = ml_mapEaseInOut_f(arg0->actorDataf[3], 8.0f, 7.0f, 0.0f, 1.0f);
                arg0->scale = progress * 0.50f + 0.5f;
                ml_vec3f_interpolate(arg0->position, &arg0->actorDataf[4], &arg0->actorDataf[0], progress);
                arg0->position[1] += func_80013970(progress * 180.0f) * 100.0f;
            }
            if (arg0->actorDataf[3] < 1.0f) {
                arg0->alpha = (s32)ml_mapEaseInOut_f(arg0->actorDataf[3], 1.0f, 0.0f, 255.0f, 0.0f);
            }
            player_pushOutOfActorSphere(arg0);
            chfloaty_updateEffects(arg0, 1);
            break;
    }
}

void chfloaty_updateState(Actor *arg0, s32 state) {
    switch (state) {
        case 1:
            actor_enableMarkerCollision(arg0);
            func_80103140(arg0, 0x923, arg0->marker->unk16);
            actor_setScale(arg0, 1.0f);
            actor_enableMarkerCollision(arg0);
            break;
        case 2:
            flag_setValueTrue(arg0->unk74_7 + 0x320);
            actor_disableMarkerCollision(arg0);
            actor_disableCollision(arg0);
            character_launchToPosition(character_getActiveIndex(), D_80800E84_chfloaty[arg0->unk74_7 - 0x32]);
            break;
        case 3:
            actor_clearShadow(arg0);
            arg0->unk50 = 1.5f;
            func_80103140(arg0, 0x924, arg0->marker->unk16);
            arg0->rotation[1] = func_8010CD28(arg0);
            chfloaty_updateEffects(arg0, 0xA);
            arg0->position[1] = collision_getFloorHeight(arg0->position, 1000.0f, -1000.0f, 0) + 100.0f;
            break;
        case 4:
            actor_clearShadow(arg0);
            actor_disableMarkerCollision(arg0);
            func_80103140(arg0, 0x924, arg0->marker->unk16);
            actor_setScale(arg0, 1.0f);
            arg0->position[1] = collision_getFloorHeight(arg0->position, 1000.0f, -1000.0f, 0) + 100.0f;
            break;
        case 5:
            character_checkInterruptWithFloat(character_getActiveIndex(), 0x6E, chfloaty_getLaunchPower(arg0));
            break;
        case 6:
            taxi_setState(arg0->unk74_7 - 0x25, 5);
            ml_vec3f_getVecFromYaw(&arg0->actorDataf[0], arg0->rotation[1], 300.0f);
            ml_vec3f_add(&arg0->actorDataf[0], arg0->position);
            arg0->actorDataf[1] = collision_getFloorHeight(&arg0->actorDataf[0], 1000.0f, -1000.0f, 0) + 100.0f;
            ml_vec3f_copy(&arg0->actorDataf[4], arg0->position);
            arg0->actorDataf[3] = 8.0f;
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
    }
    func_80102424(arg0, state);
}

s32 chfloaty_eventHandler(Actor *this, s32 event, s32 arg2) {
    Actor *spawned;

    switch (event) {
        case 0x18:
            if (this->unk70_10 != 2) {
                chfloaty_updateState(this, 2);
            }
            return 1;
        case 0x44:
            chfloaty_updateTaxiState(this, arg2);
            return 1;
        case 0x3E:
            if (flag_getValue(this->unk74_7 + 0x320) && _subaddietaxi_isInteractionAllowed(this, this->unk74_7 - 0x25)) {
                chfloaty_updateState(this, 5);
            }
            return 1;
        case 0x1F:
            actor_preDraw(this);
            switch (this->unk70_10) {
                case 1:
                    modelRender_setAppendageVisibility(3, 1);
                    break;
                case 2:
                    modelRender_setAppendageVisibility(3, 2);
                    break;
            }
            return 1;
        case 0x3D:
            spawned = func_80108528(0x486, this->position, this->rotation[1], &this);
            chfloaty_updateState(spawned, 3);
            spawned->unk74_7 = this->unk74_7;
            return 1;
        case 0x95:
            if (_subaddietaxi_claimRouteAndSaveDestination(this, this->unk74_7 - 0x25, (s32 *)_chfloaty_getTaxiCallbacks, 1)) {
                actor_setScale(this, 1.0f);
                if (!flag_getValue(this->unk74_7 + 0x320)) {
                    chfloaty_updateState(this, 1);
                } else {
                    chfloaty_updateState(this, 4);
                }
            } else if (this->unk7A_5) {
                actorMarker_mark_delete(this->marker);
                return 1;
            }
            if (this->marker->unk14 == 0x924) {
                actor_setCollisionScale(this, 0.5f);
                this->marker->unk1E[1] = -0x50;
            }
            return 1;
        default:
            return 0;
    }
}

f32 chfloaty_getLaunchPower(Actor *arg0) {
    switch (arg0->unk74_7 - 0x32) {
        case 0:
            return 15.0f;
        case 1:
            return 15.0f;
        case 2:
            return 15.0f;
        default:
            return 1000.0f;
    }
}

void chfloaty_updateEffects(Actor *arg0, s32 arg1) {
    s32 emitter;

    if (main_getFrameCountBits(1) != 0) {
        emitter = graphics_getWeatherEmitter(0x1C);
        func_800BABB8(emitter, arg0->position, arg0->position, 1.0f, D_80800EA8_chfloaty);
        particleEmitter_emitN(emitter, arg1);
    }
    chfloaty_updateMusic(arg0);
}

void chfloaty_free(Actor *arg0) {
    if (arg0->unk64_19) {
        comusic_fadeTrack(0x1C, 0, 0x7D0, arg0);
        comusic_stopTrackWhenSilent(0x1C);
        arg0->unk64_19 = FALSE;
    }
}

void chfloaty_updateMusic(Actor *this) {
    f32 dist = player_getDistanceSqFromActor(this);

    if (250000.0f < dist) {
        if (this->unk64_19) {
            comusic_fadeTrack(0x1C, 0, 2000);
            comusic_stopTrackWhenSilent(0x1C);
            this->unk64_19 = FALSE;
        }
    } else if (this->unk64_19) {
        comusic_fadeTrack(0x1C, (s32)ml_map_f(dist, 0.0f, 250000.0f, 22000.0f, 0), 2000);
    } else if (!this->unk64_19) {
        comusic_playTrackNoRestart(0x1C, (s32)ml_map_f(dist, 0.0f, 250000.0f, 22000.0f, 0.0f));
        this->unk64_19 = TRUE;
    }
}

ActorData* chfloaty_getActorData()
{
    return &D_80800EF0_chfloaty;
}
