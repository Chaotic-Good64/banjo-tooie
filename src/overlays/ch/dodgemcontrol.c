#include "common.h"
#include "gameflags.h"

// Memory of the dodgem game controller (func_80801844 creates the cars, func_808004E4 the balloons)
typedef struct {
    ActorMarker *cars[4];
    s32 scores[4];
    s32 unk20[4]; //TRUE for each player in first place
    u8 unk30[4];
    f32 balloonPosition[10][3];
    u8 balloonState[10]; //0: free, 1: in play, 2: popped for points, 3: popped by a computer player
    u8 balloonKind[10];
    u8 unkC0;
    u8 winner;
    u8 carCount;
    u8 unkC3;
    u8 unkC4;
    u8 balloonCount;
    u8 unkC6;
} DodgemControl;

// Memory of one dodgem car. Its actorDataf[3] is the speed, [4] to [6] the velocity, [7] the index of its target
typedef struct {
    f32 bounce[3]; //added to the velocity, fades out
    f32 spin;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} DodgemCar;

typedef struct {
    f32 v[3];
} DodgemVec;

typedef struct {
    s32 v[3];
} DodgemColor;

typedef struct {
    s32 v[4];
} DodgemSounds;

typedef struct {
    f32 v[4];
} DodgemYaws;

typedef struct {
    f32 v[4][3];
} DodgemStarts;

typedef struct {
    s16 text;
    s16 value;
} DodgemDialogArg;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} Struct_chdodgemcontrol_1F2C_actor;

void *actor_getAdditionalMem(Actor *, u32);
Actor *actorList_getFromMarker(ActorMarker *);
void actor_mark_delete(Actor *);
s32 collectable_isSpawned(s32, s32);
s32 flag_getAndSetValue(s32, s32);
s32 flag_getValue(s32);
void flag_setValue(s32, s32);
s32 game_isReplayMinigame(void);
s32 map_getCurrent(void);
f32 time_getDelta(void);
Actor *actor_spawnChild(s32, Actor **);
void chdodgemcontrol_updateCarAnimation(ActorMarker *, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
f32 mlAbsF(f32);
f32 func_800138D0(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
f32 ml_vec3f_magnitude(f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 func_80102D78(Actor *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
int position_isWithinRangeOf(f32 *, f32, f32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
void actor_turnToIdealYaw(Actor *, f32);
void func_80102424(Actor *, s32);
void func_80108B04(Actor *, u32);
void sfxsource_playPooled(s32, s32, f32 *, s32 *);
void light_setColors(s32, s32 *);
s32 meter_isEmpty(s32);
s32 meter_hasDroppedBelow(s32, f32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_800D24E8(s32, s32, s32);
void func_800D2770(s32, s32);
void hud_setItemIcon(s32, s32);
s32 hud_triggerItemAnimation(s32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void camera_setFixedPosition(s32);
void mapModel_setAppendageVisibility(s32, s32);
void activePlayer_checkInterrupt(s32);
void activePlayer_warpToPosition(f32 *);
void ml_vec3f_rotate_yaw(f32 *, f32 *, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void activePlayer_setRotation(f32 *);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_setAsset(s32, s32);
void particleEmitter_emitN(s32, s32);
void actor_getCenterPosition(Actor *, f32 *);
void actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void rumble_playEven(s32, f32, f32);
void actor_setAnimDuration(Actor *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 func_800F6438(u32);
void character_pushControlFlags(s32, u32);
void func_800FC6B0(s32);
void func_800FDC28(u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 _capod_hasUcamPassedTime(f32);
void _chintrotext_queueText(s32, s32, s32, s32);
void _chscorepoints_queueSpawn(s32, s32, f32 *, s32);
void _gcfrontend_resetCurrentAction(void);
void _gcfrontend_resetAction(void);
u32 _gcgoto_warpToMap(u32, u32);
s32 _gcstatusDll_getPlayerCount(void);
s32 _subaddiefade_getAlpha(Actor *);
void _subaddiefade_addAlpha(Actor *, s32);
void _subaddiemulti_restorePlayerPositions(s32);
s32 _sumultiscore_rankPlayers(s32 *, s32 *, s32 *, s32, s32);

f32 ml_mapRangeUnsafe_f(f32, f32, f32, f32, f32);
s32 actor_getAnimIndex(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_findReachedAnimTime(Actor *, f32 *);
void sfxsource_setPitch(u8, f32);
void sfxsource_setVolume(u8, s32);
void sfxsource_setSoundListVolume(s32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
s32 _subaddiejoy_getStickYaw(Actor *, s32, f32 *);

void chdodgemcontrol_interruptPlayer(s32);
void chdodgemcontrol_getRandomBalloonPosition(f32 *);
s32 chdodgemcontrol_isBalloonPositionClear(Actor *, f32 *, s32);
void chdodgemcontrol_spawnBalloon(Actor *, s32);
void chdodgemcontrol_startDialogue(Actor *, s32, s32);
void chdodgemcontrol_updateDialogue(Actor *, s32, s32);
void chdodgemcontrol_finishGame(Actor *);
void chdodgemcontrol_updateScore(Actor *, s32, s32);
void chdodgemcontrol_checkReady(Actor *);
void chdodgemcontrol_resetCars(Actor *);
Actor *chdodgemcontrol_spawnCars(Actor *);
void chdodgemcontrol_updateCars(Actor *, s32);
s32 chdodgemcontrol_separateCars(f32 *, f32 *, f32);
f32 chdodgemcontrol_getStartYaw(s32);
void chdodgemcontrol_getStartPosition(s32, f32 *);
void chdodgemcontrol_updateCar(Actor *, s32, s32);
void chdodgemcontrol_updateScoreDisplay(Actor *, s32);
void chdodgemcontrol_spawnHitEffect(Actor *, s32);
void chdodgemcontrol_playRumble(Actor *);
void chdodgemcontrol_startHitAnimation(Actor *);
void chdodgemcontrol_startLeftAnimation(Actor *);
void chdodgemcontrol_startRightAnimation(Actor *);
void chdodgemcontrol_startRearAnimation(Actor *);
void chdodgemcontrol_setNearestTurn(Actor *, f32, f32);
void chdodgemcontrol_resolveCarCollision(Actor *);
void chdodgemcontrol_setAnimationMode(Actor *, s32);
void chdodgemcontrol_updateAiTarget(Actor *actor);
void chdodgemcontrol_avoidCarAhead(Actor *actor);
void chdodgemcontrol_steerFromBoundary(Actor *actor);
void chdodgemcontrol_avoidCars(Actor *actor);
f32 chdodgemcontrol_getAcceleration(Actor *);
f32 chdodgemcontrol_getMaxSpeed(Actor *);
f32 chdodgemcontrol_getTurnSpeed(Actor *);

typedef struct {
    u8 pad0[0x50];
    void *tmem_raw_ptr;
} Struct_dodgem;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdodgemcontrol_Anim;

void chdodgemcontrol_actor306_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chdodgemcontrol_actor306_free(Actor *actor);
void chdodgemcontrol_actor306_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdodgemcontrol_actor306_eventHandler(Actor *actor, s32 message, s32 arg2);
void chdodgemcontrol_actor37F_update(Actor *actor);
void chdodgemcontrol_actor37F_free(Struct_dodgem *arg0);
void chdodgemcontrol_actor37F_init(Actor *actor);
void chdodgemcontrol_actor305_update(Actor *actor);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chdodgemcontrol_actor305_free(void *arg0);
void chdodgemcontrol_actor305_init(Actor *actor);
s32 chdodgemcontrol_actor305_eventHandler(Actor *actor, s32 message, s32 arg2);

s32 D_80804D00_chdodgemcontrol[4] = { 2, 3, 4, 4 };
s32 D_80804D10_chdodgemcontrol[4] = { 0x00130516, 0x001601F4, 0x00010DAC, 0x13880000 };
s32 D_80804D20_chdodgemcontrol[5] = { 0x0013054C, 0x000D00F3, 0x010C0018, 0x00010DAC, 0x13880000 };
s32 D_80804D34_chdodgemcontrol[5] = { 0x0013054B, 0x000D00F3, 0x010C0018, 0x00010DAC, 0x13880000 };
s32 D_80804D48_chdodgemcontrol[5] = { 0x00130661, 0x000A00B8, 0x00164650, 0x00010DAC, 0x13880000 };
s32 D_80804D5C_chdodgemcontrol[6] = { 0x00130519, 0x000D00F3, 0x010C0016, 0x46500001, 0x0DAC1388, 0x00000000 };
s32 D_80804D74_chdodgemcontrol[6] = { 0x0013062B, 0x000D00CC, 0x00E60016, 0x46500001, 0x0DAC1388, 0x00000000 };
s32 D_80804D8C_chdodgemcontrol[6] = { 0x001304B6, 0x000D00CC, 0x00E60016, 0x46500001, 0x0DAC1388, 0x00000000 };
s32 D_80804DA4_chdodgemcontrol[4] = { 0x00130515, 0x001E0001, 0x0DAC1388, 0x00000000 };

ActorData D_80804DB4_chdodgemcontrol = {
    /*0x0*/ 0x2CB,
    /*0x2*/ 0x306,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdodgemcontrol_actor306_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chdodgemcontrol_actor306_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC8,
    /*0x32*/ 0,
    /*0x34*/ chdodgemcontrol_actor306_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chdodgemcontrol_actor306_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

DodgemSounds D_80804DFC_chdodgemcontrol = { { 119, 120, 122, 121 } };
DodgemVec D_80804E0C_chdodgemcontrol = { { 0.0f, 0.0f, 0.0f } };
DodgemYaws D_80804E18_chdodgemcontrol = { { 270.0f, 90.0f, 180.0f, 0.0f } };
DodgemStarts D_80804E28_chdodgemcontrol = { { { 615.0f, 0.0f, 0.0f }, { -615.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 615.0f }, { 0.0f, 0.0f, -615.0f } } };

Struct_chdodgemcontrol_Anim D_80804E58_chdodgemcontrol[4] = {
    { 0.0f, 0, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
    { 0.54f, 0x360, 0 },
};

s32 D_80804E78_chdodgemcontrol[11] = {
    0x00161200, 0x00150000, 0x00CC002B, 0x00C00100, 0x0022004C, 0x00590026, 0x0033002D, 0x01900258,
    0x000D0014, 0x001BFCE0, 0xFDA80000,
};

s32 D_80804EA4_chdodgemcontrol[4] = { 0x001304FC, 0x0018000D, 0x00F3010C, 0x00000000 };
DodgemColor D_80804EB4_chdodgemcontrol = { { 0, 0, 0 } };
DodgemColor D_80804EC0_chdodgemcontrol = { { 0, 0, 0 } };
s16 D_80804ECC_chdodgemcontrol[4] = { 0x09E4, 0x09E8, 0x09E0, 0x0000 };
u16 D_80804ED4_chdodgemcontrol[4] = { 0x07C7, 0x07C6, 0x07C5, 0x0000 };

ActorData D_80804EDC_chdodgemcontrol = {
    /*0x0*/ 0x1FC,
    /*0x2*/ 0x37F,
    /*0x4*/ 0x7C5,
    /*0x6*/ 1,
    /*0x8*/ D_80804E58_chdodgemcontrol,
    /*0xC*/ chdodgemcontrol_actor37F_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4,
    /*0x28*/ chdodgemcontrol_actor37F_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdodgemcontrol_actor37F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chdodgemcontrol_Anim D_80804F24_chdodgemcontrol[8] = {
    { 0.0f, 0, 0 },
    { 10000000.0f, 0x105, 0 },
    { 10000000.0f, 0x105, 0 },
    { 10000000.0f, 0x105, 0 },
    { 10000000.0f, 0x105, 0 },
    { 3.33f, 0x10E, 1 },
    { 4.0f, 0x10F, 1 },
    { 4.0f, 0x110, 1 },
};

s32 D_80804F64_chdodgemcontrol[4] = { 4, 1, 3, 2 };
f32 D_80804F74_chdodgemcontrol[4] = { 0.1483f, 0.3f, 0.468f, -1.0f };
f32 D_80804F84_chdodgemcontrol[4] = { 0.07f, 0.24f, 0.4f, -1.0f };
f32 D_80804F94_chdodgemcontrol[3] = { 0.08f, 0.88f, -1.0f };
DodgemVec D_80804FA0_chdodgemcontrol = { { 0.0f, 0.0f, 0.0f } };

ActorData D_80804FAC_chdodgemcontrol = {
    /*0x0*/ 0x2CA,
    /*0x2*/ 0x305,
    /*0x4*/ 0x6BA,
    /*0x6*/ 4,
    /*0x8*/ D_80804F24_chdodgemcontrol,
    /*0xC*/ chdodgemcontrol_actor305_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chdodgemcontrol_actor305_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x20,
    /*0x32*/ 0,
    /*0x34*/ chdodgemcontrol_actor305_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chdodgemcontrol_actor305_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chdodgemcontrol_actor306_getActorData()
{
    return &D_80804DB4_chdodgemcontrol;
}
Actor *chdodgemcontrol_getCar(Actor *arg0, s32 arg1) {
    return actorList_getFromMarker(((DodgemControl *)actor_getAdditionalMem(arg0, 0))->cars[arg1]);
}

void chdodgemcontrol_warpPlayer(Actor *actor) {
    f32 position[3];
    f32 rotation[3];

    ml_vec3f_assign_value(position, 0.0f, 20.0f, 5.0f);
    ml_vec3f_rotate_yaw(position, position, actor->rotation[1]);
    ml_vec3f_add(position, actor->position);
    ml_vec3f_copy(rotation, actor->rotation);
    activePlayer_warpToPosition(position);
    activePlayer_setRotation(rotation);
}

void chdodgemcontrol_interruptPlayer(s32 arg0) {
    DodgemSounds sounds = D_80804DFC_chdodgemcontrol;

    activePlayer_checkInterrupt(sounds.v[arg0]);
}

void chdodgemcontrol_actor306_update(Actor *actor) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 respawn;
    s32 count;
    s32 j;

    switch ((s32)actor->unk70_10) {
        case 1:
            chdodgemcontrol_checkReady(actor);
            break;
        case 2:
            break;
        case 3:
            chdodgemcontrol_updateScoreDisplay(actor, 0);
            if (!meter_hasDroppedBelow(0, 6.0f) && meter_isEmpty(0)) {
                chdodgemcontrol_finishGame(actor);
            }
            respawn = FALSE;
            for (i = 0; i < mem->balloonCount; i++) {
                switch (mem->balloonState[i]) {
                    case 1:
                        count = mem->carCount;
                        for (j = 0; j < count; j++) {
                            if (ml_vec3f_distance_sq(chdodgemcontrol_getCar(actor, j)->position, mem->balloonPosition[i]) < 22500.0f) {
                                switch (actor->unk79_4) {
                                    case 0:
                                    case 1:
                                    case 2:
                                        if (j != 0) {
                                            mem->balloonState[i] = 3;
                                        } else {
                                            goto points;
                                        }
                                        break;
                                    case 3:
                                    points:
                                        _chscorepoints_queueSpawn(mem->balloonKind[i] + 1, 0, mem->balloonPosition[i], 1);
                                        chdodgemcontrol_updateScore(actor, j, mem->balloonKind[i] + 1);
                                        mem->balloonState[i] = 2;
                                        break;
                                }
                            }
                        }
                        break;
                    case 0:
                        respawn = TRUE;
                        break;
                }
            }
            if (respawn) {
                func_80108B04(actor, -1);
            }
            break;
        case 4:
            chdodgemcontrol_updateScoreDisplay(actor, 1);
            break;
    }
}

f32 rand_f(void);

s32 chdodgemcontrol_getRandomKind(void) {
    f32 r = rand_f();

    if (r < 0.5f) {
        return 0;
    }
    if (r < 0.8333333f) {
        return 1;
    }
    return 2;
}

void chdodgemcontrol_getRandomBalloonPosition(f32 *position) {
    position[0] = rand_fBounded(-645.0f, 645.0f);
    position[1] = 0.0f;
    position[2] = rand_fBounded(-645.0f, 645.0f);
}

s32 chdodgemcontrol_isBalloonPositionClear(Actor *actor, f32 *position, s32 index) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < mem->balloonCount; i++) {
        if (i != index && mem->balloonState[i] == 1) {
            if (ml_vec3f_distance_sq(mem->balloonPosition[i], position) < 40000.0f) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

void chdodgemcontrol_spawnBalloon(Actor *actor, s32 index)
{
  DodgemControl *mem;
  f32 position[3];
  Actor *balloon;
  s32 pad;
  balloon = actor_spawnChild(0x37F, &actor);
  if (((((((((1 & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu) & 0xFFFFFFFFFFFFFFFFu)
  {
    mem = actor_getAdditionalMem(actor, 0 & 0xFFFFu);
    balloon->unk3C = actor->marker;
    mem->balloonState[index] = 1;
    mem->balloonKind[index] = chdodgemcontrol_getRandomKind();
    balloon->unk6C_0 = index;
    do
    {
      chdodgemcontrol_getRandomBalloonPosition(position);
    }
    while (!chdodgemcontrol_isBalloonPositionClear(actor, position, index));
  }
  ml_vec3f_copy(balloon->position, position);
  ml_vec3f_copy(mem->balloonPosition[index], balloon->position);
}

s32 chdodgemcontrol_getScoreTarget(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 0:
        return 0x2D;
    case 1:
        return 0x2D;
    case 2:
        return 0x2D;
    case 3:
        return 0x3C;
    default:
        return 0;
    }
}

void func_800FC6B0(s32);
void func_800FDC28(u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);

void chdodgemcontrol_startDialogue(Actor *this, s32 text, s32 flags) {
    flags |= 6;
    switch (text) {
    case 0x10D9:
    case 0x10DA:
        func_800FC6B0(0x10);
        func_800FDC28(0);
        break;
    case 0x10D4:
    case 0x10D5:
    case 0x10D6:
    case 0x10EC:
    case 0x10EE:
    case 0x10F0:
        func_800FC6B0(0x16);
        func_800FDC28(0);
        break;
    case 0x10D7:
    case 0x10ED:
    case 0x10EF:
    case 0x10F1:
        func_800FC6B0(0x17);
        func_800FDC28(0);
        break;
    }
    _subaddiedialog_show(this->marker, text, flags, this->position, 0x22);
}

void chdodgemcontrol_updateDialogue(Actor *actor, s32 text, s32 arg2) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);

    switch (text) {
        case 0x10D9:
        case 0x10DA:
            _gcfrontend_resetCurrentAction();
            break;
        case 0x10FC:
            chdodgemcontrol_startDialogue(actor, 0x10D3, 0);
            break;
        case 0x10D3:
        case 0x10EB:
            func_800CE8D8(0, chdodgemcontrol_getScoreTarget(actor->unk79_4), chdodgemcontrol_getScoreTarget(actor->unk79_4));
            func_800CE88C(0, 1);
            chdodgemcontrol_updateCars(actor, 0);
            actor->unk70_10 = 3;
            func_800FDC28(0xC);
            break;
        case 0x10D4:
            flag_setValue(FLAG_0A9_UNK, 1);
            _gcgoto_warpToMap(0xDD, 5);
            break;
        case 0x10D5:
            flag_setValue(FLAG_0AA_UNK, 1);
            _gcgoto_warpToMap(0xDD, 5);
            break;
        case 0x10D6:
            flag_setValue(FLAG_0B0_UNK, 1);
            _gcgoto_warpToMap(0xDD, 5);
            break;
        case 0xCEB:
            if (game_isReplayMinigame()) {
                if (arg2 == 1) {
                    _gcfrontend_resetAction();
                } else {
                    _gcfrontend_resetCurrentAction();
                }
            } else if (arg2 == 1) {
                _gcgoto_warpToMap(map_getCurrent(), 1);
            } else {
                _gcgoto_warpToMap(0xDD, 5);
            }
            break;
        case 0x10D7:
        case 0x10EC:
        case 0x10ED:
        case 0x10EE:
        case 0x10EF:
        case 0x10F0:
        case 0x10F1:
            chdodgemcontrol_startDialogue(actor, 0xCEB, 0x40);
            break;
        case 0x10BB:
        case 0x10BC:
        case 0x10BD:
            mem->unkC4 = 1;
            break;
    }
}

s32 chdodgemcontrol_getRequiredScore(Actor *arg0) {
    u32 temp_t6;

    temp_t6 = arg0->unk79_4;
    switch (temp_t6) {                              /* irregular */
    case 0:
        return 0x3C;
    case 1:
        return 0x32;
    case 2:
        return 0x28;
    default:
        return 0;
    }
}

s32 chdodgemcontrol_actor306_eventHandler(Actor *actor, s32 message, s32 arg2) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    switch (message) {
        case 0xB:
            mem->unkC3 = 1;
            return 3;
        case 0xE:
            switch (actor->unk79_4) {
                case 0:
                    if (_capod_hasUcamPassedTime(0.5f)) {
                        chdodgemcontrol_updateCar(actor, 1, 2);
                    }
                    break;
                case 1:
                    if (_capod_hasUcamPassedTime(0.5f)) {
                        chdodgemcontrol_updateCar(actor, 2, 2);
                    }
                    break;
                case 2:
                    if (_capod_hasUcamPassedTime(0.5f)) {
                        chdodgemcontrol_updateCar(actor, 3, 2);
                    }
                    break;
            }
            return 3;
        case 0x49:
            actor = chdodgemcontrol_spawnCars(actor);
            switch (map_getCurrent()) {
                case 0xDE:
                case 0xDF:
                case 0xE0:
                    break;
                case 0x186:
                    break;
            }
            switch (actor->unk79_4) {
                case 0:
                case 1:
                case 2:
                    if (!flag_getAndSetValue(actor->unk79_4 + 0x419, TRUE) && !game_isReplayMinigame()) {
                        _capod_entrypoint_13(actor->marker, NULL, 1, 0x2020);
                        mem->unkC6 = 1;
                    } else {
                        mem->unkC4 = 1;
                        mem->unkC3 = 1;
                        camera_setFixedPosition(0);
                    }
                    break;
                case 3:
                    mem->unkC4 = 1;
                        mem->unkC3 = 1;
                    _subaddiemulti_restorePlayerPositions(0);
                    break;
            }
            break;
        case 0x2E: {
            DodgemDialogArg *dialog = (DodgemDialogArg *)&arg2;
            s32 text;
            s32 value;

            text = dialog->text;
            value = dialog->value;
            chdodgemcontrol_updateDialogue(actor, text, value);
            break;
        }
        case 0x30: {
            DodgemDialogArg *dialog = (DodgemDialogArg *)&arg2;

            switch (dialog->text) {
                case 0x10FC:
                    if (dialog->value == 0) {
                        return chdodgemcontrol_getRequiredScore(actor);
                    }
                    return chdodgemcontrol_getScoreTarget(actor->unk79_4);
                case 0x10D9:
                    return mem->winner;
                case 0x10D4:
                case 0x10D5:
                case 0x10D6:
                case 0x10EC:
                case 0x10EE:
                case 0x10F0:
                    return mem->scores[0];
                case 0x10ED:
                    return func_800D211C(0x8A);
                case 0x10EF:
                    return func_800D211C(0x8B);
                case 0x10F1:
                    return func_800D211C(0x8C);
                case 0x10D7:
                    return chdodgemcontrol_getRequiredScore(actor);
            }
            break;
        }
        case 0x3D:
            if (arg2 == -1) {
                for (i = 0; i < mem->balloonCount; i++) {
                    if (mem->balloonState[i] == 0) {
                        chdodgemcontrol_spawnBalloon(actor, i);
                        break;
                    }
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chdodgemcontrol_finishGame(Actor *actor) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s16 text;
    s32 places[4];
    s32 order[4];
    s32 winner;
    s32 i;

    actor->unk70_10 = 4;
    chdodgemcontrol_updateCars(actor, 1);
    if (actor->unk64_19) {
        switch (actor->unk79_4) {
            case 0:
                if (func_800D2054(0, 0x8A, mem->scores[0]) == 1) {
                    text = 0x10EC;
                } else {
                    text = 0x10ED;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
            case 1:
                if (func_800D2054(0, 0x8B, mem->scores[0]) == 1) {
                    text = 0x10EE;
                } else {
                    text = 0x10EF;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
            case 2:
                if (func_800D2054(0, 0x8C, mem->scores[0]) == 1) {
                    text = 0x10F0;
                } else {
                    text = 0x10F1;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
        }
    } else {
        switch (actor->unk79_4) {
            case 0:
                if (mem->scores[0] >= chdodgemcontrol_getRequiredScore(actor)) {
                    text = 0x10D4;
                    func_800D2054(0, 0x8A, mem->scores[0]);
                } else {
                    text = 0x10D7;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
            case 1:
                if (mem->scores[0] >= chdodgemcontrol_getRequiredScore(actor)) {
                    text = 0x10D5;
                    func_800D2054(0, 0x8B, mem->scores[0]);
                } else {
                    text = 0x10D7;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
            case 2:
                if (mem->scores[0] >= chdodgemcontrol_getRequiredScore(actor)) {
                    text = 0x10D6;
                    func_800D2054(0, 0x8C, mem->scores[0]);
                } else {
                    text = 0x10D7;
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
            case 3:
                winner = _sumultiscore_rankPlayers(mem->scores, places, order, 0, mem->carCount);
                for (i = 0; i < mem->carCount; i++) {
                    if (places[i] == 1) {
                        mem->unk20[i] = TRUE;
                    } else {
                        mem->unk20[i] = FALSE;
                    }
                }
                if (winner) {
                    text = 0x10D9;
                    mem->winner = winner;
                    func_800FC6B0(0x16);
                } else {
                    text = 0x10DA;
                    func_800FC6B0(0x17);
                }
                chdodgemcontrol_startDialogue(actor, text, 0);
                break;
        }
    }
}

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chdodgemcontrol_FC4;

void chdodgemcontrol_updateScore(Actor *this, s32 arg1, s32 arg2) {
    s32 *mem = actor_getAdditionalMem(this, 0);

    if (((Struct_chdodgemcontrol_FC4 *)this)->unk72_10 == 3) {
        if ((arg2 < 0) && (mem[arg1 + 4] < -arg2)) {
            return;
        }
        mem[arg1 + 4] += arg2;
        if (arg2 > 0) {
            if (arg1 == 0) {
                sfxsource_playPooled(4, 0, this->position, D_80804D34_chdodgemcontrol);
            }
        } else if (arg1 == 0) {
            sfxsource_playPooled(5, 0, this->position, D_80804D20_chdodgemcontrol);
        }
    }
}

s32 chdodgemcontrol_separateCars(f32 *arg0, f32 *arg1, f32 arg2) {
    if (ml_vec3f_within_horizontal_distance(arg0, arg2, arg1)) {
        DodgemVec sp4C = D_80804E0C_chdodgemcontrol;
        f32 sp40[3];
        f32 sp34[3];
        f32 sp30;
        f32 sp2C;

        sp30 = arg1[1];
        sp2C = arg0[1];
        ml_vec3f_copy(sp40, arg0);
        ml_vec3f_copy(sp34, arg1);
        if (arg1[0] == arg0[0] && arg1[2] == arg0[2]) {
            arg1[0] += rand_fBounded(-5.0f, 5.0f);
            arg1[2] += rand_fBounded(-5.0f, 5.0f);
        }
        sp4C.v[0] = arg0[0] - arg1[0];
        sp4C.v[1] = arg0[1] - arg1[1];
        sp4C.v[2] = arg0[2] - arg1[2];
        ml_vec3f_set_length(sp4C.v, ml_vec3f_magnitude(sp4C.v) + 5.0f);
        ml_getdiff_vec3f(arg1, sp40, sp4C.v);
        ml_vec3f_sum(arg0, sp34, sp4C.v);
        arg1[1] = sp30;
        arg0[1] = sp2C;
        return TRUE;
    }
    return FALSE;
}

f32 chdodgemcontrol_getStartYaw(s32 arg0) {
    DodgemYaws yaws = D_80804E18_chdodgemcontrol;

    return yaws.v[arg0];
}

void chdodgemcontrol_getStartPosition(s32 arg0, f32 *position) {
    DodgemStarts starts = D_80804E28_chdodgemcontrol;

    ml_vec3f_copy(position, starts.v[arg0]);
}

void chdodgemcontrol_updateIntroText(Actor *arg0, s32 arg1) {
    if ((arg1 != 0) || (game_isReplayMinigame() != 0)) {
        arg0->unk64_19 = 1;
        _chintrotext_queueText(0x18B1, arg0->unk79_4 + 0x12, 0, 0);
        return;
    }
    arg0->unk64_19 = 0;
    _chintrotext_showPending(1);
}

void chdodgemcontrol_updateObjectFlags(Actor *arg0) {
    u32 temp_t6;

    temp_t6 = arg0->unk79_4;
    switch (temp_t6) {                              /* irregular */
    case 0:
    case 1:
    case 2:
        hud_setItemIcon(0xC3, 0x5B);
        break;
    case 3:
        hud_setItemIcon(0xC3, 0x23);
        break;
    }
    hud_setItemIcon(0xC4, 0x24);
    hud_setItemIcon(0xC5, 0x25);
    hud_setItemIcon(0xC6, 0x26);
}

void chdodgemcontrol_actor306_init(Actor *actor) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    if (!func_800D211C(0x8A)) {
        func_800D2054(0, 0x8A, 3);
        func_800D2054(0, 0x8B, 3);
        func_800D2054(0, 0x8C, 3);
    }
    switch (map_getCurrent()) {
        case 0xDE:
            actor->unk79_4 = 0;
            mem->balloonCount = 3;
            chdodgemcontrol_updateIntroText(actor, flag_getValue(FLAG_0AC_UNK));
            mem->carCount = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0xDF:
            actor->unk79_4 = 1;
            mem->balloonCount = 3;
            chdodgemcontrol_updateIntroText(actor, flag_getValue(FLAG_0AD_UNK));
            mem->carCount = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0xE0:
            actor->unk79_4 = 2;
            mem->balloonCount = 3;
            chdodgemcontrol_updateIntroText(actor, collectable_isSpawned(0x16, 1));
            mem->carCount = D_80804D00_chdodgemcontrol[actor->unk79_4];
            break;
        case 0x186:
            for (i = 0; i < 8; i++) {
                if (func_800F6438(i)) {
                    character_pushControlFlags(i, 0);
                }
            }
            actor->unk79_4 = 3;
            mem->carCount = _gcstatusDll_getPlayerCount();
            mem->balloonCount = 3;
            break;
    }
    if (mem->balloonCount > 10) {
        mem->balloonCount = 10;
    }
    mem->unkC3 = 0;
    chdodgemcontrol_resetCars(actor);
    mapModel_setAppendageVisibility(1, 1);
    chdodgemcontrol_updateObjectFlags(actor);
}

void chdodgemcontrol_actor306_free(Actor *actor) {
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            break;
    }
}

void _capod_entrypoint_14(void);
void camera_setFixedPosition(s32);
void mapModel_setAppendageVisibility(s32, s32);

void chdodgemcontrol_checkReady(Actor *this) {
    u8 *local;
    s32 i;
    s32 text;

    local = (u8 *)actor_getAdditionalMem(this, 0);
    if (flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
        return;
    }
    for (i = 0; i < local[0xC2]; i++) {
        if (local[0x30 + i] == 0) {
            return;
        }
    }
    if (!local[0xC3] || !local[0xC4]) {
        return;
    }
    if (local[0xC6]) {
        _capod_entrypoint_14();
    }
    switch (this->unk79_4) {
        case 0:
        case 1:
        case 2:
            camera_setFixedPosition(0);
            break;
        case 3:
            break;
    }
    mapModel_setAppendageVisibility(1, 0);
    if (this->unk79_4 == 3) {
        text = 0x10EB;
    } else if (!this->unk64_19) {
        text = 0x10FC;
    } else {
        text = 0x10D3;
    }
    chdodgemcontrol_startDialogue(this, text, 0);
    this->unk70_10 = 2;
}

typedef struct {
    u8 pad0[0x64];
    u32 pad64_29 : 3;
    u32 unk64_27 : 2;
    u32 pad64_0 : 27;
} Struct_chdodgemcontrol_1744;

void chdodgemcontrol_setCarMode(Actor *actor, Actor *car) {
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            switch (car->unk6C_0) {
                case 0:
                    car->unk64_29 = TRUE;
                    ((Struct_chdodgemcontrol_1744 *)car)->unk64_27 = 0;
                    break;
                case 1:
                    car->unk64_24 = TRUE;
                    break;
            }
            break;
        case 3:
            car->unk64_29 = FALSE;
            ((Struct_chdodgemcontrol_1744 *)car)->unk64_27 = car->unk6C_0;
            break;
    }
}

void chdodgemcontrol_resetCars(Actor *actor) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < mem->carCount; i++) {
        mem->unk30[i] = 0;
        mem->cars[i] = NULL;
    }
}

typedef struct {
    ActorMarker *unk0[0x30];
    u8 padC0[2];
    u8 unkC2;
} Struct_chdodgemcontrol_1844;

void chdodgemcontrol_initCar(Actor *, s32);
void chdodgemcontrol_setCarMode(Actor *, Actor *);

Actor *chdodgemcontrol_spawnCars(Actor *this) {
    s32 kind;
    Struct_chdodgemcontrol_1844 *mem;
    ActorMarker **marker;
    Actor *dodgem;
    s32 count;
    s32 i;

    kind = this->unk79_4;
    mem = (Struct_chdodgemcontrol_1844 *)actor_getAdditionalMem(this, 0);
    count = mem->unkC2;
    for (i = 0, marker = mem->unk0; i < count; i++) {
        dodgem = actor_spawnChild(0x305, &this);
        dodgem->unk3C = this->marker;
        *marker = dodgem->marker;
        dodgem->unk79_4 = kind;
        chdodgemcontrol_initCar(this, i);
        actor_copySpawnSettings(dodgem, this);
        chdodgemcontrol_setCarMode(this, dodgem);
        marker++;
    }
    return this;
}

void chdodgemcontrol_initCar(Actor *actor, s32 index) {
    DodgemControl *mem;
    Actor *car;

    mem = actor_getAdditionalMem(actor, 0);
    car = actorList_getFromMarker(mem->cars[index]);

    chdodgemcontrol_getStartPosition(index, car->position);
    car->rotation[1] = chdodgemcontrol_getStartYaw(index);
    car->unk54 = car->rotation[1];
    car->unk6C_0 = index;
    mem->scores[index] = 0;
    mem->unk30[index] = 1;
}

void chdodgemcontrol_updateCars(Actor *arg0, s32 arg1) {
    s32 var_s0;
    DodgemControl *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    var_s0 = 0;
    if ((s32) temp_v0->carCount > 0) {
        do {
            chdodgemcontrol_updateCar(arg0, var_s0, arg1);
            var_s0 += 1;
        } while (var_s0 < (s32) temp_v0->carCount);
    }
}

void chdodgemcontrol_updateCar(Actor *actor, s32 index, s32 arg2) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);

    if (mem->cars[index]) {
        chdodgemcontrol_updateCarAnimation(mem->cars[index], arg2);
    }
}

void chdodgemcontrol_updateScoreDisplay(Actor *actor, s32 arg1) {
    DodgemControl *mem = actor_getAdditionalMem(actor, 0);
    s32 count;
    s32 i;

    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            count = 1;
            break;
        case 3:
            count = mem->carCount;
            break;
    }
    for (i = 0; i < count; i++) {
        if (!mem->unkC0) {
            func_800D2770(i + 0xC3, 0);
        } else {
            func_800D24E8(i + 0xC3, mem->scores[i], 0);
        }
        if (arg1 && mem->unk20[i]) {
            hud_triggerItemAnimation(i + 0xC3);
        }
    }
    mem->unkC0 = 1;
}

void chdodgemcontrol_spawnHitEffect(Actor *actor, s32 sprite) {
    s32 emitter = func_800B53A4(0xC);
    f32 position[3];

    actor_getCenterPosition(actor, position);
    func_800BABB8(emitter, position, position, 1.0f, &D_80804E78_chdodgemcontrol);
    particleEmitter_setAsset(emitter, sprite);
    particleEmitter_emitN(emitter, 0xC);
    _subaddieaudioquick_playSound(actor, position, D_80804EA4_chdodgemcontrol);
}

void func_80102424(Actor*, s32);

void chdodgemcontrol_setCarState(Actor *arg0, s32 arg1, s32 arg2) {
    func_80102424(arg0, arg2);
    if (arg0->unk70_10 == 3) {
        _subaddiefade_startFadeOutAndHold(arg0);
    }
}

void chdodgemcontrol_actor37F_update(Actor *actor) {
    Actor *parent = actorList_getFromMarker(actor->unk3C);
    DodgemControl *mem = actor_getAdditionalMem(parent, 0);

    switch (actor->unk70_10) {
        case 1:
            _subaddiefade_addAlpha(actor, 7);
            if (_subaddiefade_getAlpha(actor) == 0xFF) {
                chdodgemcontrol_setCarState(actor, parent, 2);
            }
            break;
        case 2:
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else {
                chdodgemcontrol_setCarState(actor, parent, 3);
            }
            break;
        case 3:
            _subaddiefade_addAlpha(actor, -7);
            break;
    }
    switch (actor->unk70_10) {
        case 3: {
            DodgemColor color = D_80804EB4_chdodgemcontrol;

            color.v[mem->balloonKind[actor->unk6C_0]] = _subaddiefade_getAlpha(actor);
            light_setColors(((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50, color.v);
            if (_subaddiefade_getAlpha(actor) == 0) {
                mem->balloonState[actor->unk6C_0] = 0;
                actor_mark_delete(actor);
            }
            break;
        }
        case 1: {
            DodgemColor color = D_80804EC0_chdodgemcontrol;

            color.v[mem->balloonKind[actor->unk6C_0]] = _subaddiefade_getAlpha(actor);
            light_setColors(((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50, color.v);
            break;
        }
    }
    if ((s32)actor->unk70_10 < 3) {
        switch (mem->balloonState[actor->unk6C_0]) {
            case 2:
                chdodgemcontrol_spawnHitEffect(actor, D_80804ECC_chdodgemcontrol[mem->balloonKind[actor->unk6C_0]]);
                mem->balloonState[actor->unk6C_0] = 0;
                actor_mark_delete(actor);
                break;
            case 3:
                mem->balloonState[actor->unk6C_0] = 0;
                actor_mark_delete(actor);
                break;
        }
    }
}

void chdodgemcontrol_actor37F_free(Struct_dodgem *arg0) {
    if (arg0->tmem_raw_ptr != NULL) {
        light_free(arg0->tmem_raw_ptr);
    }
}

void actor_setModelKeepAnimCtrl(Actor *, s32, s32);
s32 light_createNew(void);
void light_setNearFar(s32, f32, f32);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
void light_setPosition(s32, f32 *);
void _subaddiefade_startFadeIn(Actor *);

typedef struct {
    u8 pad0[0xB6];
    u8 unkB6[0xE];
    u8 unkC4;
    u8 unkC5;
    u8 unkC6;
} Struct_chdodgemcontrol_1F2C;

void chdodgemcontrol_actor37F_init(Actor *actor) {
    s32 light;
    Struct_chdodgemcontrol_1F2C *mem;

    mem = (Struct_chdodgemcontrol_1F2C *)actor_getAdditionalMem((Actor *)actorList_getFromMarker(actor->unk3C), 0);
    actor->scale = 0.8f;
    actor_setModelKeepAnimCtrl(actor, D_80804ED4_chdodgemcontrol[mem->unkB6[actor->unk6C_0]], actor->marker->unk16);
    ((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50 = light_createNew();
    light_setNearFar(((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50, actor->scale * 500.0f, actor->scale * 800.0f);
    spawnQueue_bundle_s32_2(((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50, 0, 0, 0);
    light_setPosition(((Struct_chdodgemcontrol_1F2C_actor *)actor)->unk50, actor->position);
    _subaddiefade_startFadeIn(actor);
    switch (actor->unk6C_0) {
        case 0:
            actor->unk58 = 6.0f;
            break;
        case 1:
            actor->unk58 = 5.0f;
            break;
        case 2:
            actor->unk58 = 4.0f;
            break;
    }
    mem->unkC4 = 0;
    mem->unkC6 = 0;
}

ActorData* chdodgemcontrol_actor37F_getActorData()
{
    return &D_80804EDC_chdodgemcontrol;
}
s32 chdodgemcontrol_actor305_eventHandler(Actor *actor, s32 message, s32 arg2) {
    switch (message) {
    case 0x1F:
        actor_preDraw(actor);
        modelRender_setAppendageVisibility(3, D_80804F64_chdodgemcontrol[actor->unk6C_0]);
        modelRender_setAppendageVisibility(4, D_80804F64_chdodgemcontrol[actor->unk6C_0]);
        break;
    default:
        return 0;
    }
    return 1;
}

void chdodgemcontrol_playRumble(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);

    if (!(mem->unk1C > 0.0f)) {
        mem->unk1C = 1.5f;
        if (actor->unk6C_0 == 0 || actor->unk64_29) {
            rumble_playEven(actor->unk6C_0, 0.5f, 1.0f);
        }
    }
}

void chdodgemcontrol_updateCarMotion(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    f32 turn;
    f32 distance;
    f32 step[3];
    f32 bounce[3];
    f32 front[3];

    turn = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54);
    actor->actorDataf[3] *= 0.95f;
    turn = mlAbsF(func_800138D0(turn));
    distance = chdodgemcontrol_getTurnSpeed(actor) * (1.1f - turn) * delta;
    mem->spin *= 0.8f;
    ml_vec3f_getVecFromYaw(step, actor->rotation[1], -40.0f);
    ml_vec3f_add(actor->position, step);
    if (!actor_isNearIdealYaw(actor, distance)) {
        actor_turnToIdealYaw(actor, distance);
    }
    actor->rotation[1] += mem->spin;
    ml_vec3f_getVecFromYaw(step, actor->rotation[1], 40.0f);
    ml_vec3f_add(actor->position, step);
    ml_vec3f_getVecFromYaw(front, actor->rotation[1], 48.75f);
    ml_vec3f_add(front, actor->position);
    ml_vec3f_getVecFromYaw(bounce, actor->rotation[1], actor->actorDataf[3]);
    ml_vec3f_add(bounce, mem->bounce);
    if (bounce[0] < 0.0f) {
        bounce[0] = -bounce[0];
    }
    if (bounce[2] < 0.0f) {
        bounce[2] = -bounce[2];
    }
    if (actor->position[0] < -629.0f) {
        actor->position[0] = -629.0f;
        ml_vec3f_getVecFromYaw(mem->bounce, 90.0f, bounce[0] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (front[0] < -655.0f) {
        f32 offset[3];

        front[0] = -655.0f;
        ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 48.75f);
        actor->position[0] = front[0] - offset[0];
        ml_vec3f_getVecFromYaw(mem->bounce, 90.0f, bounce[0] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (actor->position[0] > 629.0f) {
        actor->position[0] = 629.0f;
        ml_vec3f_getVecFromYaw(mem->bounce, 270.0f, bounce[0] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (front[0] > 655.0f) {
        f32 offset[3];

        front[0] = 655.0f;
        ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 48.75f);
        actor->position[0] = front[0] - offset[0];
        ml_vec3f_getVecFromYaw(mem->bounce, 270.0f, bounce[0] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (actor->position[2] > 629.0f) {
        actor->position[2] = 629.0f;
        ml_vec3f_getVecFromYaw(mem->bounce, 180.0f, bounce[2] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (front[2] > 655.0f) {
        f32 offset[3];

        front[2] = 655.0f;
        ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 75.0f);
        actor->position[2] = front[2] - offset[2];
        ml_vec3f_getVecFromYaw(mem->bounce, 180.0f, bounce[2] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (actor->position[2] < -629.0f) {
        actor->position[2] = -629.0f;
        ml_vec3f_getVecFromYaw(mem->bounce, 0.0f, bounce[2] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    if (front[2] < -655.0f) {
        f32 offset[3];

        front[2] = -655.0f;
        ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 48.75f);
        actor->position[2] = front[2] - offset[2];
        ml_vec3f_getVecFromYaw(mem->bounce, 0.0f, bounce[2] * 1.25f);
        actor->actorDataf[3] = 0.0f;
        chdodgemcontrol_playRumble(actor);
    }
    ml_vec3f_getVecFromYaw(&actor->actorDataf[4], actor->rotation[1], actor->actorDataf[3]);
    ml_vec3f_add(&actor->actorDataf[4], mem->bounce);
    ml_vec3f_apply_scale(&actor->actorDataf[4], delta);
    ml_vec3f_add(actor->position, &actor->actorDataf[4]);
    ml_vec3f_apply_scale(mem->bounce, 0.7f);
    if (mem->unk18 != 0.0f) {
        mem->unk18 -= delta;
    }
    chdodgemcontrol_resolveCarCollision(actor);
}

void chdodgemcontrol_startAnimation(Actor *arg0) {
    anctrl_setPlaybackType(actor_getAnimCtrl(), 1);
    anctrl_setDirection(actor_getAnimCtrl(arg0), 1);
    anctrl_start(actor_getAnimCtrl(arg0));
}

void chdodgemcontrol_startIdleAnimation(Actor *arg0) {
    anctrl_setIndex(actor_getAnimCtrl(), 0x105);
    actor_setAnimDuration(arg0, 10000000.0f);
    chdodgemcontrol_startAnimation(arg0);
}

void chdodgemcontrol_startHitAnimation(Actor *actor) {
    anctrl_setIndex(actor_getAnimCtrl(actor), 0x10B);
    actor_setAnimDuration(actor, 0.9f);
    chdodgemcontrol_startAnimation(actor);
    if (actor->unk64_20) {
        chdodgemcontrol_interruptPlayer(0);
    }
}

void chdodgemcontrol_startLeftAnimation(Actor *actor) {
    anctrl_setIndex(actor_getAnimCtrl(actor), 0x108);
    actor_setAnimDuration(actor, 0.9f);
    chdodgemcontrol_startAnimation(actor);
    if (actor->unk64_20) {
        chdodgemcontrol_interruptPlayer(1);
    }
}

void chdodgemcontrol_startRightAnimation(Actor *actor) {
    anctrl_setIndex(actor_getAnimCtrl(actor), 0x109);
    actor_setAnimDuration(actor, 0.9f);
    chdodgemcontrol_startAnimation(actor);
    if (actor->unk64_20) {
        chdodgemcontrol_interruptPlayer(2);
    }
}

void chdodgemcontrol_startRearAnimation(Actor *actor) {
    anctrl_setIndex(actor_getAnimCtrl(actor), 0x10A);
    actor_setAnimDuration(actor, 0.9f);
    chdodgemcontrol_startAnimation(actor);
    if (actor->unk64_20) {
        chdodgemcontrol_interruptPlayer(3);
    }
}

void chdodgemcontrol_updateSteering(Actor *actor) {
    f32 diff = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], actor->unk54);

    if (actor->unk64_20) {
        if (diff > 10.0f) {
            activePlayer_checkInterrupt(0x75);
        } else if (diff < -10.0f) {
            activePlayer_checkInterrupt(0x76);
        } else {
            activePlayer_checkInterrupt(0x74);
        }
    } else if (diff > 10.0f) {
        switch (actor_getAnimIndex(actor)) {
            case 0x105:
                anctrl_setIndex(actor_getAnimCtrl(actor), 0x106);
                actor_setAnimDuration(actor, 0.5f);
                anctrl_setPlaybackType(actor_getAnimCtrl(actor), 1);
                anctrl_setDirection(actor_getAnimCtrl(actor), 1);
                anctrl_start(actor_getAnimCtrl(actor));
                break;
            case 0x107:
                if (anctrl_isPlayingForward(actor_getAnimCtrl(actor))) {
                    anctrl_setDirection(actor_getAnimCtrl(actor), 0);
                    actor_setAnimDuration(actor, 3.0f);
                } else if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
        }
    } else if (diff < -10.0f) {
        switch (actor_getAnimIndex(actor)) {
            case 0x105:
                anctrl_setIndex(actor_getAnimCtrl(actor), 0x107);
                actor_setAnimDuration(actor, 0.5f);
                anctrl_setPlaybackType(actor_getAnimCtrl(actor), 1);
                anctrl_setDirection(actor_getAnimCtrl(actor), 1);
                anctrl_start(actor_getAnimCtrl(actor));
                break;
            case 0x106:
                if (anctrl_isPlayingForward(actor_getAnimCtrl(actor))) {
                    actor_setAnimDuration(actor, 3.0f);
                    anctrl_setDirection(actor_getAnimCtrl(actor), 0);
                } else if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
        }
    } else {
        switch (actor_getAnimIndex(actor)) {
            case 0x105:
                break;
            case 0x106:
                if (anctrl_isPlayingForward(actor_getAnimCtrl(actor))) {
                    actor_setAnimDuration(actor, 3.0f);
                    anctrl_setDirection(actor_getAnimCtrl(actor), 0);
                } else if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
            case 0x107:
                if (anctrl_isPlayingForward(actor_getAnimCtrl(actor))) {
                    actor_setAnimDuration(actor, 3.0f);
                    anctrl_setDirection(actor_getAnimCtrl(actor), 0);
                } else if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
            case 0x108:
            case 0x109:
            case 0x10A:
            case 0x10B:
                if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                    chdodgemcontrol_startIdleAnimation(actor);
                }
                break;
        }
    }
}

void chdodgemcontrol_actor305_update(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    f32 volume;
    f32 stick;

    if (mem->unk1C >= 0.0f) {
        mem->unk1C -= delta;
    }
    if (actor->actorDataf[3] > 10.0f) {
        volume = ml_mapRangeUnsafe_f(actor->actorDataf[3], chdodgemcontrol_getMaxSpeed(actor) * 0.1f, chdodgemcontrol_getMaxSpeed(actor), 2000.0f, 15000.0f);
        _subaddieaudioloop_update(actor, actor->position, 1, D_80804D10_chdodgemcontrol);
        sfxsource_setPitch(actor->unk5F, ml_mapRangeUnsafe_f(actor->actorDataf[3], chdodgemcontrol_getMaxSpeed(actor) * 0.5f, chdodgemcontrol_getMaxSpeed(actor), 0.85f, 1.1f));
        sfxsource_setVolume(actor->unk5F, (s32)volume);
        if (rand_f() < 0.01f) {
            sfxsource_setSoundListVolume((s32)volume);
            sfxsource_playPooled(8, 0, actor->position, D_80804DA4_chdodgemcontrol);
        }
    }
    if (actor->unk64_20) {
        chdodgemcontrol_warpPlayer(actor);
    }
    switch (actor->unk70_10) {
        case 4:
            actor->actorDataf[3] *= 0.8f;
            break;
        case 3:
            actor->unk54 = _subaddiejoy_getStickYaw(actor, (s32)actor->rotation[1], &stick);
            if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor)) {
                actor->actorDataf[3] += stick * chdodgemcontrol_getAcceleration(actor);
            }
            chdodgemcontrol_updateCarMotion(actor);
            if (!actor->unk64_29) {
                actor->unk70_10 = 2;
            }
            chdodgemcontrol_updateSteering(actor);
            break;
        case 2:
            if (actor->unk64_29) {
                actor->unk70_10 = 3;
            }
            if (mem->unk10 <= 0.0f) {
                chdodgemcontrol_updateAiTarget(actor);
                if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor)) {
                    actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
                }
                if (mem->unk14 > 0.0f) {
                    mem->unk14 -= delta;
                } else {
                    actor->unk50 -= delta;
                }
            } else {
                mem->unk10 -= delta;
                if (mem->unk14 > 0.0f) {
                    mem->unk14 -= delta;
                    if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor) * 0.5f) {
                        actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
                    }
                } else {
                    chdodgemcontrol_avoidCarAhead(actor);
                    chdodgemcontrol_steerFromBoundary(actor);
                    chdodgemcontrol_avoidCars(actor);
                }
            }
            chdodgemcontrol_updateCarMotion(actor);
            chdodgemcontrol_updateSteering(actor);
            break;
        case 5:
            if (actor_isAnimAt(actor, 0.7283f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804D48_chdodgemcontrol);
            }
            if (actor_findReachedAnimTime(actor, D_80804F74_chdodgemcontrol)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804D5C_chdodgemcontrol);
            }
            if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                chdodgemcontrol_setAnimationMode(actor, 4);
            }
            break;
        case 6:
            if (actor_findReachedAnimTime(actor, D_80804F84_chdodgemcontrol)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804D74_chdodgemcontrol);
            }
            if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                chdodgemcontrol_setAnimationMode(actor, 4);
            }
            break;
        case 7:
            if (actor_findReachedAnimTime(actor, D_80804F94_chdodgemcontrol)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804D8C_chdodgemcontrol);
            }
            if (actor_isAnimAt(actor, 0.39f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804D48_chdodgemcontrol);
            }
            if (anctrl_isStopped(actor_getAnimCtrl(actor))) {
                chdodgemcontrol_setAnimationMode(actor, 4);
            }
            break;
    }
}

void chdodgemcontrol_avoidCars(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    Actor *parent = actorList_getFromMarker(actor->unk3C);
    DodgemControl *control = actor_getAdditionalMem(parent, 0);
    s32 i;
    Actor *other;
    f32 probe[3];

    for (i = 0; i < control->carCount; i++) {
        if (actor->unk6C_0 != i) {
            other = chdodgemcontrol_getCar(parent, i);
            ml_vec3f_getVecFromYaw(probe, actor->rotation[1] - 145.0f, 325.0f);
            ml_vec3f_add(probe, actor->position);
            if (ml_vec3f_within_horizontal_distance(probe, 110.0f, other->position)) {
                mem->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    actor->unk54 = actor->rotation[1] - 65.0f;
                } else {
                    actor->unk54 = actor->rotation[1] + 65.0f;
                }
                if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor)) {
                    actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
                }
                mem->unk14 = 0.25f;
            }
            ml_vec3f_getVecFromYaw(probe, actor->rotation[1] + 145.0f, 325.0f);
            ml_vec3f_add(probe, actor->position);
            if (ml_vec3f_within_horizontal_distance(probe, 110.0f, other->position)) {
                mem->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    actor->unk54 = actor->rotation[1] - 65.0f;
                } else {
                    actor->unk54 = actor->rotation[1] + 65.0f;
                }
                if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor)) {
                    actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
                }
                mem->unk14 = 0.25f;
            }
        }
    }
}

void chdodgemcontrol_avoidCarAhead(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    Actor *parent = actorList_getFromMarker(actor->unk3C);
    DodgemControl *control = actor_getAdditionalMem(parent, 0);
    s32 i;
    Actor *other;
    f32 probe[3];
    f32 index;

    for (i = 0; i < control->carCount; i++) {
        if (actor->unk6C_0 != i && (mem->unk10 > 0.0f || actor->actorDataf[7] != (index = i))) {
            other = chdodgemcontrol_getCar(parent, i);
            ml_vec3f_getVecFromYaw(probe, actor->rotation[1] + 20.0f, 325.0f);
            ml_vec3f_add(probe, actor->position);
            if (ml_vec3f_within_horizontal_distance(probe, 150.0f, other->position)) {
                mem->unk10 = 1.0f;
                actor->unk54 = actor->rotation[1] - 65.0f;
                if (actor->actorDataf[3] > chdodgemcontrol_getMaxSpeed(actor) * 0.25f) {
                    actor->actorDataf[3] -= chdodgemcontrol_getAcceleration(actor) * 2;
                }
                mem->unk14 = 0.25f;
            }
            ml_vec3f_getVecFromYaw(probe, actor->rotation[1] - 20.0f, 325.0f);
            ml_vec3f_add(probe, actor->position);
            if (ml_vec3f_within_horizontal_distance(probe, 150.0f, other->position)) {
                mem->unk10 = 1.0f;
                actor->unk54 = actor->rotation[1] + 65.0f;
                if (actor->actorDataf[3] > chdodgemcontrol_getMaxSpeed(actor) * 0.25f) {
                    actor->actorDataf[3] -= chdodgemcontrol_getAcceleration(actor) * 2;
                }
                mem->unk14 = 0.25f;
            }
        }
    }
}

void chdodgemcontrol_setNearestTurn(Actor *actor, f32 arg1, f32 arg2) {
    f32 diff1 = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], arg1);
    f32 diff2 = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], arg2);

    if (diff1 < 0.0f) {
        diff1 = -diff1;
    }
    if (diff2 < 0.0f) {
        diff2 = -diff2;
    }
    if (diff1 < diff2) {
        actor->unk54 = arg1;
    } else {
        actor->unk54 = arg2;
    }
}

void chdodgemcontrol_steerFromBoundary(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    f32 scale = rand_fBounded(0.6f, 0.75f);
    DodgemVec center;
    f32 yaw;

    if (actor->position[0] > 720.0f * scale || actor->position[0] < -720.0f * scale
        || actor->position[2] > 720.0f * scale || actor->position[2] < -720.0f * scale) {
        center = D_80804FA0_chdodgemcontrol;
        yaw = func_80102D78(actor, center.v);
        chdodgemcontrol_setNearestTurn(actor, rand_fBounded(15.0f, 70.0f) + yaw, yaw - rand_fBounded(15.0f, 70.0f));
        if (actor->actorDataf[3] > chdodgemcontrol_getMaxSpeed(actor) * 0.5f) {
            actor->actorDataf[3] -= chdodgemcontrol_getAcceleration(actor);
        }
        if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor) * 0.5f) {
            actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
        }
        mem->unk14 = 0.25f;
    } else if (actor->actorDataf[3] < chdodgemcontrol_getMaxSpeed(actor) * 0.75f) {
        actor->actorDataf[3] += chdodgemcontrol_getAcceleration(actor);
    }
}

void chdodgemcontrol_resolveCarCollision(Actor *actor) {
    DodgemCar *mem = actor_getAdditionalMem(actor, 0);
    Actor *parent = actorList_getFromMarker(actor->unk3C);
    DodgemControl *control = actor_getAdditionalMem(parent, 0);
    s32 i;
    Actor *other;
    DodgemCar *otherMem;
    f32 center[3];
    f32 front[3];
    f32 otherFront[3];
    s32 angle;
    f32 diff;
    f32 length;
    f32 pad;
    f32 position[3];
    f32 otherPosition[3];
    f32 offset[3];
    f32 otherOffset[3];

    for (i = 0; i < control->carCount; i++) {
        if (actor->unk6C_0 != i) {
            other = chdodgemcontrol_getCar(parent, i);
            otherMem = actor_getAdditionalMem(other, 0);
            center[0] = other->position[0];
            center[1] = other->position[1];
            center[2] = other->position[2];
            ml_vec3f_getVecFromYaw(front, actor->rotation[1], 75.0f);
            ml_vec3f_add(front, actor->position);
            ml_vec3f_getVecFromYaw(otherFront, other->rotation[1], 48.75f);
            ml_vec3f_add(otherFront, other->position);
            if (position_isWithinRangeOf(actor->position, 182.0f, center) || position_isWithinRangeOf(front, 156.0f, center)
                || position_isWithinRangeOf(actor->position, 156.0f, otherFront) || position_isWithinRangeOf(front, 130.0f, otherFront)) {
                length = ml_vec3f_magnitude(&actor->actorDataf[4]);
                if (i == (s32)actor->actorDataf[7]) {
                    actor->unk50 = 0.0f;
                }
                if (ml_vec3f_magnitude(&other->actorDataf[4]) <= length) {
                    angle = ml_getYawBetween(other->position, actor->position);
                    diff = ml_balancedNormalizeAngle_diff_f(other->rotation[1], angle);
                    if (mem->unk18 <= 0.0f) {
                        sfxsource_playPooled(1, 0, actor->position, D_80804D5C_chdodgemcontrol);
                        mem->unk18 = 1.0f;
                    }
                    if (diff > -45.0f && diff < 45.0f) {
                        chdodgemcontrol_startHitAnimation(other);
                    }
                    if (diff < -45.0f && diff > -135.0f) {
                        chdodgemcontrol_startRightAnimation(other);
                    }
                    if (diff > 45.0f && diff < 135.0f) {
                        chdodgemcontrol_startRearAnimation(other);
                    }
                    if (diff < -135.0f || diff > 135.0f) {
                        chdodgemcontrol_startLeftAnimation(other);
                    }
                    if (actor->actorDataf[3] < 150.0f) {
                        actor->actorDataf[3] = 150.0f;
                    }
                    if (actor->unk6C_0 == 0 && parent->unk79_4 != 3) {
                        actor->actorDataf[3] *= 0.8999938965f;
                        ml_vec3f_getVecFromYaw(mem->bounce, angle, actor->actorDataf[3] * 0.5f);
                    } else {
                        actor->actorDataf[3] *= 0.6999969482f;
                        ml_vec3f_getVecFromYaw(mem->bounce, angle, actor->actorDataf[3] * 1);
                    }
                    if (i == 0 && parent->unk79_4 != 3) {
                        other->actorDataf[3] *= 0.5f;
                        ml_vec3f_getVecFromYaw(otherMem->bounce, angle, -actor->actorDataf[3] * 3.0f);
                    } else {
                        other->actorDataf[3] *= 0.6999969482f;
                        ml_vec3f_getVecFromYaw(otherMem->bounce, angle, -actor->actorDataf[3] * 1);
                    }
                    ml_vec3f_getVecFromYaw(offset, actor->rotation[1], 48.75f);
                    ml_vec3f_getVecFromYaw(otherOffset, other->rotation[1], 48.75f);
                    chdodgemcontrol_separateCars(actor->position, other->position, 170.625f);
                    ml_vec3f_sum(position, offset, actor->position);
                    chdodgemcontrol_separateCars(position, other->position, 170.625f);
                    ml_getdiff_vec3f(actor->position, position, offset);
                    ml_vec3f_sum(otherPosition, otherOffset, other->position);
                    chdodgemcontrol_separateCars(actor->position, otherPosition, 136.5f);
                    ml_getdiff_vec3f(other->position, otherPosition, otherOffset);
                    ml_vec3f_sum(position, offset, actor->position);
                    ml_vec3f_sum(otherPosition, otherOffset, other->position);
                    chdodgemcontrol_separateCars(position, otherPosition, 136.5f);
                    ml_getdiff_vec3f(other->position, otherPosition, otherOffset);
                    ml_getdiff_vec3f(actor->position, position, offset);
                    diff = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], angle + 180);
                    if (diff > -45.0f && diff < 45.0f) {
                        chdodgemcontrol_playRumble(actor);
                    }
                    if (diff < -45.0f && diff > -135.0f) {
                        chdodgemcontrol_playRumble(actor);
                    }
                    if (diff > 45.0f && diff < 135.0f) {
                        chdodgemcontrol_playRumble(actor);
                    }
                    if (diff < -135.0f || diff > 135.0f) {
                        chdodgemcontrol_playRumble(actor);
                    }
                    diff = ml_balancedNormalizeAngle_diff_f(actor->rotation[1], angle);
                    if (diff > -80.0f && diff < 10.0f) {
                        mem->spin = actor->actorDataf[3] * 0.01f;
                    }
                    if (diff < 80.0f && diff > 10.0f) {
                        mem->spin = actor->actorDataf[3] * -0.01f;
                    }
                    if (diff > -170.0f && diff < -100.0f) {
                        mem->spin = actor->actorDataf[3] * -0.01f;
                    }
                    if (diff < 170.0f && diff > 80.0f) {
                        mem->spin = actor->actorDataf[3] * 0.01f;
                    }
                    diff = ml_balancedNormalizeAngle_diff_f(other->rotation[1], angle);
                    if (diff > -80.0f && diff < 10.0f) {
                        otherMem->spin = actor->actorDataf[3] * -0.01f;
                    }
                    if (diff < 80.0f && diff > 10.0f) {
                        otherMem->spin = actor->actorDataf[3] * 0.01f;
                    }
                    if (diff > -170.0f && diff < -100.0f) {
                        otherMem->spin = actor->actorDataf[3] * 0.01f;
                    }
                    if (diff < 170.0f && diff > 80.0f) {
                        otherMem->spin = actor->actorDataf[3] * -0.01f;
                    }
                }
            }
        }
    }
}

void chdodgemcontrol_setAnimationMode(Actor *arg0, s32 arg1) {
    func_80101FDC();
    if ((arg1 == 5) || (arg1 == 6) || (arg1 == 7)) {
        anctrl_setPlaybackType(actor_getAnimCtrl(arg0, arg1), 2);
        return;
    }
    anctrl_setPlaybackType(actor_getAnimCtrl(arg0, arg1), 1);
}

void chdodgemcontrol_updateCarAnimation(ActorMarker *marker, s32 arg1) {
    Actor *actor = actorList_getFromMarker(marker);

    switch (arg1) {
        case 2:
            switch (actor->unk6C_0) {
                case 1:
                    _subaddiedialog_show(actor->unk3C, 0x10BB, 4, actor->position, 0x78);
                    break;
                case 2:
                    _subaddiedialog_show(actor->unk3C, 0x10BD, 4, actor->position, 0x78);
                    break;
                case 3:
                    _subaddiedialog_show(actor->unk3C, 0x10BC, 4, actor->position, 0x78);
                    break;
            }
            /* fallthrough */
        case 3:
            switch (actor->unk6C_0) {
                case 1:
                    chdodgemcontrol_setAnimationMode(actor, 5);
                    break;
                case 2:
                    chdodgemcontrol_setAnimationMode(actor, 7);
                    break;
                case 3:
                    chdodgemcontrol_setAnimationMode(actor, 6);
                    break;
            }
            break;
        case 0:
            chdodgemcontrol_setAnimationMode(actor, 2);
            break;
        case 1:
            chdodgemcontrol_setAnimationMode(actor, 4);
            break;
    }
}

void ml_vec3f_clear(f32 *);
void activePlayer_checkInterrupt(s32);
void func_80103140(Actor *, u32, u16);
void activePlayer_checkInterruptWithMarker(s32, ActorMarker *);

typedef struct {
    f32 unk0[3];
    f32 unkC;
} Struct_chdodgemcontrol_440C;

void chdodgemcontrol_actor305_init(Actor *actor) {
    Struct_chdodgemcontrol_440C *mem;

    mem = (Struct_chdodgemcontrol_440C *)actor_getAdditionalMem(actor, 0);
    actor->scale = 0.65f;
    ml_vec3f_clear(mem->unk0);
    mem->unkC = 0.0f;
    switch (actor->unk79_4) {
        case 0:
        case 1:
        case 2:
            switch (actor->unk6C_0) {
                case 0:
                    func_80103140(actor, 0x828, actor->marker->unk16);
                    activePlayer_checkInterruptWithMarker(0x27, actor->marker);
                    activePlayer_checkInterrupt(0x74);
                    actor->unk64_20 = TRUE;
                    break;
                case 1:
                    chdodgemcontrol_setAnimationMode(actor, 5);
                    break;
                case 2:
                    chdodgemcontrol_setAnimationMode(actor, 7);
                    break;
                case 3:
                    chdodgemcontrol_setAnimationMode(actor, 6);
                    break;
            }
            break;
        case 3:
            if (actor->unk6C_0 < _gcstatusDll_getPlayerCount()) {
                actor->unk64_29 = TRUE;
            }
            break;
    }
}

void activePlayer_checkInterrupt(s32);
typedef struct { u8 pad[0x64]; u32 hi : 11; u32 b : 1; u32 lo : 20; } BF_w64_20;

void chdodgemcontrol_actor305_free(void *arg0) {
    if (((BF_w64_20 *)(arg0))->b) {
        activePlayer_checkInterrupt(0x28);
    }
}

f32 chdodgemcontrol_getAcceleration(Actor *arg0) {
    u32 temp_t6;

    temp_t6 = arg0->unk79_4;
    switch (temp_t6) {                              /* irregular */
    case 0:
    case 1:
    case 2:
        if (!(arg0->unk6C_0)) {
            return 60.0f;
        }
        return 50.0f;
    case 3:
        return 60.0f;
    default:
        return 0.0f;
    }
}

f32 chdodgemcontrol_getMaxSpeed(Actor *arg0) {
    u32 temp_t6;

    temp_t6 = arg0->unk79_4;
    switch (temp_t6) {                              /* irregular */
    case 0:
        if (!(arg0->unk6C_0)) {
            return 600.0f;
        }
        return 400.0f;
    case 1:
        if (!(arg0->unk6C_0)) {
            return 600.0f;
        }
        return 500.0f;
    case 2:
        if (!(arg0->unk6C_0)) {
            return 600.0f;
        }
        return 600.0f;
    case 3:
        return 600.0f;
    default:
        return 0.0f;
    }
}

f32 chdodgemcontrol_getTurnSpeed(Actor *arg0) {
    u32 temp_t6;

    temp_t6 = arg0->unk79_4;
    switch (temp_t6) {                              /* irregular */
    case 0:
    case 1:
    case 2:
        if (!(arg0->unk6C_0)) {
            return 800.0f;
        }
        return 600.0f;
    case 3:
        return 600.0f;
    default:
        return 0.0f;
    }
}

void chdodgemcontrol_updateAiTarget(Actor *actor) {
    Actor *parent = actorList_getFromMarker(actor->unk3C);
    DodgemControl *mem = actor_getAdditionalMem(parent, 0);
    Actor *player;
    s32 i;
    s32 count;
    s32 balloon;
    s32 pad;
    f32 target[3];

    if (parent->unk79_4 == 3) {
        if (actor->unk50 <= 0.0f) {
            balloon = rand_iBounded(0, mem->balloonCount);
            if (mem->balloonState[balloon] == 1) {
                actor->actorDataf[7] = balloon;
            }
            actor->unk50 = rand_fBounded(3.0f, 5.0f);
        }
        actor->unk54 = ml_getYawBetween(actor->position, mem->balloonPosition[(s32)actor->actorDataf[7]]);
    } else {
        player = chdodgemcontrol_getCar(parent, 0);
        count = 0;
        for (i = 1; i < mem->carCount; i++) {
            if (actor->unk6C_0 != i) {
                if (ml_vec3f_distance_sq(chdodgemcontrol_getCar(parent, i)->position, player->position) < 90000.0f) {
                    count++;
                }
            }
        }
        if (count >= 2) {
            if (actor->unk50 <= 0.0f) {
                target[1] = 0.0f;
                target[0] = rand_fBounded(-600.0f, 600.0f);
                target[2] = rand_fBounded(-600.0f, 600.0f);
                actor->unk54 = ml_getYawBetween(actor->position, target);
                actor->unk50 = rand_fBounded(0.5f, 1.5f);
            }
        } else {
            actor->unk54 = ml_getYawBetween(actor->position, player->position);
        }
    }
}

ActorData* chdodgemcontrol_actor305_getActorData()
{
    return &D_80804FAC_chdodgemcontrol;
}
