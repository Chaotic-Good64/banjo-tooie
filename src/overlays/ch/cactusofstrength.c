#include "common.h"

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    u8 padC[0x1C];
    f32 unk28;
    f32 unk2C;
    u8 pad30[0xC];
    s32 unk3C;
    u8 pad40[0x10];
    s32 unk50;
} Struct_ch_cactusofstrength_arg0;

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
} Struct_ch_cactusofstrength_sp1C;

f32 _mlwave_getWaveValue(void *, f32, f32);
s32 _mlwave_isCrossing(void *, f32);
s32 activePlayer_getActionForTarget(ActorMarker* arg0);
void func_80102424(Actor *, s32);
u32 _gcaudiolist_play(u32);
void func_80103110(Actor *, u32);
s32 event_sendToActorsOfType(s32, s32, s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _sudeflect_updateSphereCollisions(f32 *, f32, f32, s32);
s32 timer_reachedZero(f32 *);
void func_80101FDC(Actor *, u32);
s32 meter_isActive(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void _subaddieDll_entrypoint_4(Actor *, u32);
f32 sqrtf(f32);
void comusic_playTrackNoRestart(s32 arg0, s32 arg1);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
u32 character_getActiveIndex(void);
void character_setControlsLocked(u32, s32);
void *actor_getAdditionalMem(Actor *, u32);
void mlwave_update(f32 *arg0);
void _chexploder_queueAtPosition(void *, void *, u32);
s32 timer_secondsToTicks(f32);
s32 dustEmitter_spawnPuff(s32, s32, s32, s32, f32, f32, s32, s32, s32);
s32 sfxsource_playAtPosition(s32, s32, s32, s32, f32, f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
f32 rand_fBounded(f32, f32);
f32 mlAbsF(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);
void sfxsource_setPitch(u8, f32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_play(u8);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
void _subaddieaudioquick_playSound(Actor*, f32[3], s32*);

void chcactusofstrength_handleHit(Actor *actor, s32 arg1);
void chcactusofstrength_recordHit(Actor *actor, s32 arg1);
void chcactusofstrength_finishMeter(Struct_ch_cactusofstrength_arg0 *arg0);
void chcactusofstrength_startTargetWave(Struct_ch_cactusofstrength_arg0 *arg0);
void chcactusofstrength_resetTarget(Actor *arg0);
void chcactusofstrength_spawnParticles(Actor *actor, f32 height);
void chcactusofstrength_updateLoopSound(Actor *this);
void chcactusofstrength_spawnPrize(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chcactusofstrength_Anim;

void chcactusofstrength_actor139_update(Actor *this);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chcactusofstrength_actor139_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcactusofstrength_actor139_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chcactusofstrength_actor13B_update(Actor *actor);
void chcactusofstrength_actor13B_init(Struct_ch_cactusofstrength_arg0 *arg0);
s32 chcactusofstrength_actor13B_eventHandler(Actor *this, s32 arg1, s32 arg2);
void chcactusofstrength_actor13A_update(Actor *actor);
void chcactusofstrength_actor13A_init(u8 *arg0);
s32 chcactusofstrength_actor13A_eventHandler(Actor *this, s32 arg1, s32 arg2);

Struct_chcactusofstrength_Anim D_80800CE0_chcactusofstrength[4] = {
    { 0.0f, 0, 0 },
    { 0.35f, 0xD4, 68 },
    { 0.3f, 0xD4, 2 },
    { 0.25f, 0xD5, 2 },
};

ActorData D_80800D00_chcactusofstrength = {
    /*0x0*/ 0x18B,
    /*0x2*/ 0x139,
    /*0x4*/ 0x754,
    /*0x6*/ 1,
    /*0x8*/ D_80800CE0_chcactusofstrength,
    /*0xC*/ chcactusofstrength_actor139_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcactusofstrength_actor139_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chcactusofstrength_actor139_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D48_chcactusofstrength = {
    /*0x0*/ 0x18D,
    /*0x2*/ 0x13B,
    /*0x4*/ 0x78E,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcactusofstrength_actor13B_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1F4,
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
    /*0x34*/ chcactusofstrength_actor13B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chcactusofstrength_actor13B_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D90_chcactusofstrength = {
    /*0x0*/ 0x18C,
    /*0x2*/ 0x13A,
    /*0x4*/ 0x77C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcactusofstrength_actor13A_update,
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
    /*0x34*/ chcactusofstrength_actor13A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chcactusofstrength_actor13A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800DD8_chcactusofstrength[12] = {
    0x001D09E6, 0x002B0059, 0x00730022, 0x004C0066, 0x00190026, 0x00150000, 0x00800027, 0xFF9CFF9C,
    0x00640064, 0x002D00E1, 0x012C011A, 0x00000000,
};

u32 D_80800E08_chcactusofstrength[4] = { 0x001304AD, 0x000100C8, 0x09C40003, 0x00000000 };
s32 D_80800E18_chcactusofstrength[3] = { 0x0013051A, 0x00166D60, 0x00000000 };

s32 D_80800E24_chcactusofstrength[16] = {
    0x0411001D, 0x09DD002B, 0x06000800, 0x00220180, 0x02000480, 0x06000015, 0x00000026, 0x00190000,
    0x0007002D, 0x009600FA, 0x00208E75, 0x16C0000A, 0xFF9C0019, 0xFF9C0064, 0x004B0064, 0x00000000,
};

s32 D_80800E64_chcactusofstrength[3] = { 0x00130413, 0x000A00E6, 0x00000000 };

ActorData* chcactusofstrength_actor139_getActorData()
{
    return &D_80800D00_chcactusofstrength;
}

ActorData* chcactusofstrength_actor13B_getActorData()
{
    return &D_80800D48_chcactusofstrength;
}

ActorData* chcactusofstrength_actor13A_getActorData()
{
    return &D_80800D90_chcactusofstrength;
}

void chcactusofstrength_actor139_update(Actor *this) {
    switch (this->unk70_10) {
        case 2:
            if (actor_isAnimStopped(this)) {
                if (this->unk6C_0 != 0) {
                    this->unk6C_0--;
                } else {
                    func_80102424(this, 3);
                    this->unk6C_0 = timer_secondsToTicks(0.5f);
                }
            }
            break;
        case 3:
            if (actor_isAnimStopped(this)) {
                func_80102424(this, 1);
                _gcaudiolist_play(0);
                func_80103110(this, 0);
            }
            break;
    }
}

void chcactusofstrength_actor139_init(s32 arg0) 
{
}

void chcactusofstrength_handleHit(Actor *actor, s32 arg1) {
    s32 hit;

    if (&arg1) {}
    if (actor->unk70_10 == 1) {
        switch (activePlayer_getActionForTarget(actor->marker)) {
            case 1:
                hit = 1;
                break;
            case 0xB:
                hit = 2;
                break;
            default:
                hit = 4;
                break;
        }
        if (hit != -1) {
            func_80102424(actor, 2);
            _gcaudiolist_play(0);
            func_80103110(actor, 1);
            actor->unk6C_0 = 8;
            event_sendToActorsOfType(0x13B, 0xA, hit);
        }
    }
}

s32 chcactusofstrength_actor139_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40:
            chcactusofstrength_handleHit(actor, *(s32 *)&arg2);
            break;
        default:
            return 0;
    }
    return 1;
}

void chcactusofstrength_actor13B_update(Actor *actor) {
    f32 position[3];

    ml_vec3f_copy(position, actor->position);
    ml_translateAngleDist(position, 135.0f, -55.0f);
    _sudeflect_updateSphereCollisions(position, 60.0f, 75.0f, 2);
    chcactusofstrength_updateLoopSound(actor);
    switch (actor->unk70_10) {
        case 1:
            chcactusofstrength_finishMeter(actor);
            break;
        case 2:
            chcactusofstrength_spawnParticles(actor, 20.0f);
            if (actor->unk58 > 0.0f) {
                if (timer_reachedZero(&actor->unk58)) {
                    break;
                }
            } else {
                actor->position[1] += actor->actorDataf[3];
                if (actor->position[1] >= actor->actorDataf[5]) {
                    actor->position[1] = actor->actorDataf[5];
                    chcactusofstrength_startTargetWave(actor);
                    actor->unk64_16 = FALSE;
                    func_80101FDC(actor, 4);
                } else {
                    actor->actorDataf[3] -= 5.0f;
                    if (actor->actorDataf[3] <= 0.0f) {
                        func_80101FDC(actor, 1);
                    }
                }
            }
            break;
        case 3:
            chcactusofstrength_spawnParticles(actor, -20.0f);
            actor->position[1] += actor->actorDataf[3];
            actor->actorDataf[3] -= (actor->actorDataf[3] > 0) ? 10.0f : 5.0f;
            if (actor->actorDataf[3] < -50.0f) {
                actor->actorDataf[3] = -50.0f;
            }
            if (actor->position[1] <= actor->actorDataf[4]) {
                actor->position[1] = actor->actorDataf[4];
                chcactusofstrength_resetTarget(actor);
            }
            break;
    }
}

void chcactusofstrength_actor13B_init(Struct_ch_cactusofstrength_arg0 *arg0) {
    arg0->unk50 = 0;
    arg0->unk28 = (f32) arg0->unk8;
    arg0->unk2C = 1200.0f;
    if (collectable_isSpawned(0x1E, 1, arg0) != 0) {
        actor_mark_delete(arg0);
    }
}

s32 chcactusofstrength_actor13B_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Actor *v;

    switch (arg1) {
        case 0xA:
            chcactusofstrength_recordHit(this, arg2);
            break;
        case 0xB:
            if (arg2 == 2) {
                actor_mark_delete(this);
            }
            character_setControlsLocked(character_getActiveIndex(), 0);
            return 3;
        case 0x95:
            v = _subaddiefind_findNearestActor(this->position, 0x13A, -1, 0);
            if (v != NULL) {
                *(s32 *)((u8 *)this + 0x3C) = *(s32 *)v;
                break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chcactusofstrength_recordHit(Actor *actor, s32 arg1) {
    f32 height = 0.0f;
    f32 distance = actor->actorDataf[5] - actor->actorDataf[4];
    s32 hits = ((Struct_ch_cactusofstrength_arg0 *)actor)->unk50;

    if (hits != 0 && !meter_isActive(0)) {
        return;
    }
    if (((Struct_ch_cactusofstrength_arg0 *)actor)->unk50 & arg1) {
        return;
    }
    switch (arg1) {
        case 1:
            ((Struct_ch_cactusofstrength_arg0 *)actor)->unk50 |= 1;
            height = distance * 0.25f;
            break;
        case 2:
            ((Struct_ch_cactusofstrength_arg0 *)actor)->unk50 |= 2;
            height = distance * 0.25f;
            break;
        case 4:
            ((Struct_ch_cactusofstrength_arg0 *)actor)->unk50 |= 4;
            height = distance * 0.50001f;
            break;
    }
    if (hits == 0) {
        func_800CE8D8(0, 20.0f, 0x14);
        func_800CE88C(0, 1);
        _subaddieDll_entrypoint_4(actor, 1);
    }
    func_80101FDC(actor, 2);
    actor->actorDataf[3] = sqrtf(10.0f * height);
    if ((((Struct_ch_cactusofstrength_arg0 *)actor)->unk50 & 7) != 7) {
        comusic_playTrackNoRestart(0xE, -1);
        actor->unk58 = 0.2f;
        _capod_entrypoint_13(actor->marker, 0, 0xAA, 0x800);
        character_setControlsLocked(character_getActiveIndex(), 1);
    } else {
        comusic_playTrackNoRestart(0x10, -1);
        _capod_entrypoint_13(actor->marker, 0, 2, 0x800);
        character_setControlsLocked(character_getActiveIndex(), 1);
    }
}

void chcactusofstrength_finishMeter(Struct_ch_cactusofstrength_arg0 *arg0) {
    if ((arg0->unk50 != 0) && (meter_isEmpty(0) != 0)) {
        if (meter_isActive(0) != 0) {
            func_800CE88C(0, 0);
        }
        func_80101FDC(arg0, 3);
    }
}

void chcactusofstrength_startTargetWave(Struct_ch_cactusofstrength_arg0 *arg0) {
    Struct_ch_cactusofstrength_sp1C *sp1C;
    void *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0->unk3C);
    sp1C = temp_v0;
    func_80101FDC(temp_v0, 2);
    func_80103110(sp1C, 1);
    sp1C->unk58 = 2.5f;
    _mlwave_init(actor_resizeAdditionalMem(sp1C, 1, 0x1C), 0x42C80000, 0x42A00000);
}

void chcactusofstrength_resetTarget(Actor *arg0) {
    dustEmitter_spawnPuff((s32)arg0->position, 0, 0, 1, 0.5f, 0.0f, 0x7D, 0xFA, 0);
    sfxsource_playAtPosition(0x417, 0x3F800000, 0x7D00, (s32)arg0->position, 1250.0f, 2500.0f);
    func_80101FDC(arg0, 1);
    *(s32 *)((u8 *)arg0 + 0x50) = 0;
    _subaddieDll_entrypoint_4(arg0, 1);
}

void chcactusofstrength_spawnParticles(Actor *actor, f32 height) {
    s32 emitter;
    f32 offset[3];
    f32 pos[3];
    f32 top[3];
    s32 i;
    ml_vec3f_copy(pos, actor->position);
    ml_vec3f_copy(top, pos);
    top[1] += height;
    emitter = func_800B53A4(2);
    for (i = 0; i < 2; i++) {
        ml_vec3f_getVecFromYaw(offset, rand_fBounded(0.0f, 270.0f), 20.0f);
        ml_vec3f_add(offset, pos);
        func_800BABB8(emitter, offset, top, 1.0f, D_80800DD8_chcactusofstrength);
    }
}

void chcactusofstrength_updateLoopSound(Actor *this) {
    f32 pad;
    f32 volume;

    switch (this->unk70_10) {
        case 2:
        case 3:
            if (this->unk5F == 0) {
                _subaddieaudioloop_update(this, this->position, 1, D_80800E08_chcactusofstrength);
            }
            if (this->unk5F != 0) {
                volume = mlAbsF(this->actorDataf[3]);
                volume = ml_min_f(volume, 20.0f);
                volume = ml_max_f(5.0f, volume);
                volume = ml_map_f(volume, 5.0f, 20.0f, 1.1f, 1.4f);
                sfxsource_playSoundList(this->unk5F, this->position, 0);
                sfxsource_setPitch(this->unk5F, volume);
                sfxsource_play(this->unk5F);
            }
            break;
        default:
            _subaddieaudioloop_freeActorSource(this);
            break;
    }
}

void chcactusofstrength_actor13A_update(Actor *actor) {
    s32 pad;
    void *wave;
    f32 position[3];

    if (actor->unk70_10 == 2) {
        wave = actor_getAdditionalMem(actor, 1);
        _mlwave_update(wave);
        actor->rotation[2] = _mlwave_getWaveValue(wave, -20.0f, 20.0f);
        if (_mlwave_isCrossing(wave, 0.75f) || _mlwave_isCrossing(wave, 0.25f)) {
            _subaddieaudioquick_playSound(actor, actor->position, D_80800E18_chcactusofstrength);
        }
        if (timer_reachedZero(&actor->unk58)) {
            ml_vec3f_copy(position, actor->actorDataf);
            ml_translateAngleDist(position, actor->rotation[1], -60.0f);
            position[1] -= 40.0f;
            _chexploder_queueAtPosition(actor, position, 3);
        }
    }
}

void chcactusofstrength_actor13A_init(u8 *arg0)
{
  if (collectable_isSpawned(0x1E, 1, arg0) != 0)
  {
    actor_mark_delete(arg0);
    return;
  }
  ml_vec3f_copy(arg0 + 0x18, arg0 + 4);
  *((f32 *) (((s8 *) arg0) + 8)) = (f32) ((*((f32 *) (((s8 *) arg0) + 8))) + 225.0f);
}

s32 chcactusofstrength_actor13A_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    Actor *a;

    switch (arg1) {
        case 0x90:
            chcactusofstrength_spawnPrize(this);
            actor_mark_delete(this);
            return 1;
        case 0x95:
            a = _subaddiefind_findNearestActor(this->position, 0x13B, -1, 0);
            if (a != NULL) {
                *(ActorMarker **)((u8 *)this + 0x3C) = a->marker;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chcactusofstrength_spawnPrize(Actor *actor) {
    Actor *other = actorList_getFromMarker(actor->unk3C);

    func_800BABB8(0, actor->position, actor->position, actor->scale, D_80800E24_chcactusofstrength);
    _subaddieaudioquick_playSound(actor, actor->position, D_80800E64_chcactusofstrength);
    collectable_spawnItem(0x1E, 1, NULL, 1, NULL);
    ((Struct_ch_cactusofstrength_arg0 *)other)->unk50 = 0;
    if (meter_isActive(0)) {
        func_800CE88C(0, 0);
    }
}
