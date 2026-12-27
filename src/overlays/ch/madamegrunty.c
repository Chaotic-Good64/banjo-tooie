#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x34];
    f32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
} Struct_ch_madamegrunty_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chmadamegrunty_arg2;

typedef struct {
    u8 pad0[0x64];
    u32 pad64_21 : 11;
    u32 unk64_20 : 1;
    u32 pad64_0 : 20;
} Struct_chmadamegrunty_2BC;

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    f32 unk8;
} Struct_chmadamegrunty_AF0;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} Struct_chmadamegrunty_564;

typedef struct {
    s32 sfxId;
    f32 time;
    f32 volume;
} Struct_chmadamegrunty_Sound;

f32 ml_map_f(f32, f32, f32, f32, f32);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
void sfxsource_playSoundList(u8, f32 *, s32 *);
void character_affectCurrentHealth(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiedialog_isPlayerAvailable(void);
void character_resetDrone(s32);
void character_setDroneCallback(s32, void *, ActorMarker *);
void character_droneToPositionAtAverageSpeed(s32, f32 *, f32);
void func_8010D5DC(void);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void character_setControlState(s32, s32);
int rand_percentChance(f32);
void _capod_entrypoint_14(void);
s32 character_checkInterruptWithFloat(s32, s32, f32);
f32 rand_fBounded(f32, f32);
s32 ability_getValue(s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void inventory_addValue(s32, s32);
void cheat_setTypeable(s32);
void soundEffect_play(s32);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxsource_play(u8);
void _chdoormake_entrypoint_7(void *, f32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);

void chmadamegrunty_startDrone(Actor *arg0);
void chmadamegrunty_moveDrone(Actor *this);
void chmadamegrunty_finishDrone(Actor *this);
void chmadamegrunty_updateDrone(Actor *this);
s32 chsilo_chooseLaunchPointDialog(Struct_chmadamegrunty_564 *arg0);
void chsilo_updateState(Actor *actor);
void chmadamegrunty_updateDialogue(Actor *this, s32 arg1, s32 arg2);
void chmadamegrunty_setState(Struct_ch_madamegrunty_arg0 *arg0, s32 arg1);
s32 chmadamegrunty_isInInterval(f32 arg0, f32 arg1, f32 arg2);
s32 chmadamegrunty_updateTimedSounds(Actor *this);
void chmadamegrunty_playSound(Actor *this, s32 sfxId, f32 volume);

void chmadamegrunty_update(Actor *arg0);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chmadamegrunty_init(Struct_ch_madamegrunty_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chmadamegrunty_eventHandler(Actor *this, s32 arg1, Struct_chmadamegrunty_arg2 arg2);
void _chdoor_update(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chmadamegrunty_actor3D4_init(Struct_ch_madamegrunty_arg0 *arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

Struct_chmadamegrunty_AF0 D_80800AF0_chmadamegrunty[8] = {
    { -1, -1, 0, 0.01f },
    { 64, 49, 0x140000, 0.11f },
    { 65, 44, 0x50000, 0.11f },
    { 67, 45, 0x50000, 0.11f },
    { 70, 9, 0xA0000, 0.11f },
    { 71, 18, 0x50000, 0.11f },
    { -1, -1, 0x10000, 0.11f },
    { -1, -1, -0x10000, 0.33f },
};

ActorData D_80800B50_chmadamegrunty = {
    /*0x0*/ 0x1AC,
    /*0x2*/ 0x14F,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmadamegrunty_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmadamegrunty_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ chmadamegrunty_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800B98_chmadamegrunty = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3D4,
    /*0x4*/ 0x701,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmadamegrunty_actor3D4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chmadamegrunty_Sound D_80800BE0_chmadamegrunty[9] = {
    { 0x415, 0.1f, 0.9f },
    { 0x417, 0.15f, 0.9f },
    { 0x427, 0.2f, 1.0f },
    { 0x40D, 0.35f, 1.0f },
    { 0x424, 0.45f, 1.0f },
    { 0x415, 0.6f, 1.0f },
    { 0x417, 0.65f, 1.0f },
    { 0x423, 0.7f, 1.0f },
    { 0x492, 0.85f, 1.0f },
};

s32 D_80800C4C_chmadamegrunty[2] = { 0x00020018, 0x00000000 };

ActorData* chmadamegrunty_actor14F_getActorData()
{
    return &D_80800B50_chmadamegrunty;
}

ActorData* chmadamegrunty_actor3D4_getActorData()
{
    return &D_80800B98_chmadamegrunty;
}

void chmadamegrunty_init(Struct_ch_madamegrunty_arg0 *arg0) {
    if (flag_getValue(FLAG3_A02_UNK) != 0) {
        func_80101FDC(arg0, 7);
        arg0->unk58 = 20.0f;
    }
}

void chmadamegrunty_update(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 1:
        chmadamegrunty_startDrone(arg0);
        break;
    case 5:
        if (!chmadamegrunty_updateTimedSounds(arg0)) {
            character_affectCurrentHealth(character_getActiveIndex(), -1);
            chmadamegrunty_finishDrone(arg0);
        }
        break;
    case 6:
        if (timer_reachedZero(&arg0->unk58)) {
            chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)arg0, arg0->unk64_20 ? 7 : 1);
            arg0->unk64_20 = FALSE;
        }
        break;
    case 7:
        if (timer_reachedZero_dupe(&arg0->unk58) && _subaddiedialog_isPlayerAvailable() && _subaddiedialog_show(arg0->marker, 0x10CB, 0, NULL, 0x43)) {
            chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)arg0, 1);
            event_sendToActorsOfType(0x3D4, 7, 0);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    case 2:
    case 3:
    case 4:
        break;
    }
}

s32 chmadamegrunty_eventHandler(Actor *this, s32 arg1, Struct_chmadamegrunty_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chmadamegrunty_updateDialogue(this, arg2.unk0, arg2.unk2);
            break;
        case 0x32:
            chmadamegrunty_updateDrone(this);
            break;
        default:
            return 0;
            return 1;
    }
    return 1;
}

void chmadamegrunty_startDrone(Actor *arg0) {
    s32 temp_v0;

    temp_v0 = character_getActiveIndex();
    if ((func_800F6438(temp_v0) != 0) && (character_canReadInput(temp_v0) != 0) && (actor_isWithinActiveRegion(arg0) != 0) && (character_includedInTransformMask(temp_v0, 0x10000) == 0)) {
        character_resetDrone(temp_v0);
        character_setDroneCallback(temp_v0, func_8010D5DC, arg0->marker);
        character_droneToPositionAtAverageSpeed(temp_v0, arg0->position, 170.0f);
        chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *) arg0, 2);
        _capod_entrypoint_13(arg0->marker, 0, 0xAE, 0x20);
    }
}

void chmadamegrunty_moveDrone(Actor *this) {
    f32 sp24[3];

    ml_vec3f_getVecFromYaw(sp24, *(f32 *)((u8 *)this + 0x48), 400.0f);
    ml_vec3f_add(sp24, this->position);
    character_setControlState(character_getActiveIndex(), 0);
    character_resetDrone(character_getActiveIndex());
    character_setDroneCallback(character_getActiveIndex(), func_8010D5DC, this->marker);
    character_droneToPositionAtAverageSpeed(character_getActiveIndex(), sp24, 170.0f);
    chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)this, 4);
    ((Struct_chmadamegrunty_2BC *)this)->unk64_20 = rand_percentChance(0.25f);
    if (((Struct_chmadamegrunty_2BC *)this)->unk64_20) {
        event_sendToActorsOfType(0x3D4, 8, 0);
    }
    _capod_entrypoint_14();
}

void chmadamegrunty_finishDrone(Actor *this) {
    character_setControlState(character_getActiveIndex(), 0);
    character_checkInterruptWithFloat(character_getActiveIndex(), 0x44, this->rotation[1]);
    chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)this, 6);
    this->unk58 = 1.5f;
    this->unk64_20 = rand_percentChance(0.25f);
    if (this->unk64_20) {
        event_sendToActorsOfType(0x3D4, 8, 0);
    }
    _capod_entrypoint_14();
}

void chmadamegrunty_updateDrone(Actor *this) {
    switch (this->unk70_10) {
        case 2:
            if (!character_includedInTransformMask(character_getActiveIndex(), 0x201)) {
                _subaddiedialog_show(this->marker, 0x10A0, 0xF, NULL, 0x43);
                chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)this, 3);
            } else {
                _subaddiedialog_show(this->marker, 0x109F, 0xF, NULL, 0x43);
                chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)this, 3);
            }
            character_setControlState(character_getActiveIndex(), 2);
            break;
        case 4:
            chmadamegrunty_setState((Struct_ch_madamegrunty_arg0 *)this, (this->unk64_20) ? 7 : 1);
            this->unk64_20 = FALSE;
            break;
    }
}

s32 chsilo_chooseLaunchPointDialog(Struct_chmadamegrunty_564 *arg0) {
    f32 total;
    f32 sum;
    f32 pick;
    s32 i;

    total = 0.0f;
    sum = 0.0f;
    for (i = 0; i < 8; i++) {
        if (D_80800AF0_chmadamegrunty[i].unk2 == -1 || ability_getValue(D_80800AF0_chmadamegrunty[i].unk2)) {
            total += D_80800AF0_chmadamegrunty[i].unk8;
        }
    }
    pick = rand_fBounded(0.0f, total);
    for (i = 0; i < 8; i++) {
        if (D_80800AF0_chmadamegrunty[i].unk2 == -1 || ability_getValue(D_80800AF0_chmadamegrunty[i].unk2)) {
            sum += D_80800AF0_chmadamegrunty[i].unk8;
            if (pick <= sum) {
                arg0->unk50 = i;
                return i + 0x10A1;
            }
        }
    }
    return 0;
}

void chsilo_updateState(Actor *actor) {
    f32 sp34[3];
    u32 sp30;

    sp30 = ((Struct_chmadamegrunty_564 *)actor)->unk50;
    ml_vec3f_copy(sp34, actor->position);
    ml_translateAngleDist(sp34, actor->rotation[1], 400.0f);
    switch (sp30) {
        case 0:
            cheat_setTypeable(6);
            soundEffect_play(0xE);
            _subaddiedialog_show(actor->marker, 0x10A9, 0xE, NULL, 0x43);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            inventory_addValue(D_80800AF0_chmadamegrunty[sp30].unk0, ((s16 *)&D_80800AF0_chmadamegrunty[sp30].unk4)[0]);
            chmadamegrunty_moveDrone(actor);
            break;
        case 6:
            character_affectCurrentHealth(character_getActiveIndex(), 1);
            chmadamegrunty_moveDrone(actor);
            break;
        case 7:
            func_80101FDC(actor, 5);
            ((Struct_ch_madamegrunty_arg0 *)actor)->unk58 = 4.0f;
            break;
    }
}

void chmadamegrunty_updateDialogue(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x109F:
            _subaddiedialog_show(this->marker, chsilo_chooseLaunchPointDialog(this), 0xE, NULL, 0x43);
            break;
        case 0x10A9:
            chmadamegrunty_moveDrone(this);
            break;
        case 0x10A0:
            chmadamegrunty_moveDrone(this);
            break;
        default:
            chsilo_updateState(this);
        case 0x10CA:
            break;
        case 0x10CB:
            break;
    }
}

void chmadamegrunty_setState(Struct_ch_madamegrunty_arg0 *arg0, s32 arg1) {
    func_80101FDC();
    if (arg1 == 7) {
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk58 = 60.0f;
        _subaddiedialog_show(arg0->unk0, 0x10CA, 4, 0, 0x43);
    }
}

s32 chmadamegrunty_isInInterval(f32 arg0, f32 arg1, f32 arg2) {
    if ((arg0 <= arg2) && (arg2 < arg1)) {
        return 1;
    }
    return 0;
}

s32 chmadamegrunty_updateTimedSounds(Actor *this) {
    f32 oldTime;
    s32 finished;
    s32 i;

    oldTime = this->unk58;
    finished = timer_reachedZero(&this->unk58);
    for (i = 0; i < 9; i++) {
        if (chmadamegrunty_isInInterval(this->unk58, oldTime, ml_map_f(D_80800BE0_chmadamegrunty[i].time, 0.0f, 1.0f, 4.0f, 0.0f))) {
            chmadamegrunty_playSound(this, D_80800BE0_chmadamegrunty[i].sfxId, D_80800BE0_chmadamegrunty[i].volume);
        }
    }
    return !finished;
}

void chmadamegrunty_playSound(Actor *this, s32 sfxId, f32 volume) {
    u8 source;

    source = _subaddieaudioquick_newSoundSource(this, this->position);
    sfxsource_playSoundList(source, this->position, D_80800C4C_chmadamegrunty);
    sfxsource_setSfxId(source, sfxId);
    sfxsource_setPitch(source, rand_fBounded(-0.05f, 0.05f) + volume);
    sfxsource_play(source);
}

void chmadamegrunty_actor3D4_init(Struct_ch_madamegrunty_arg0 *arg0) {
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, arg0->unk38 * 200.0f, 0x2812, 0xA02) != 0) {
        _chdoormake_setMotionSpeed(arg0, 1.0f);
        _chdoormake_entrypoint_7(arg0, 1.0f);
    }
}
