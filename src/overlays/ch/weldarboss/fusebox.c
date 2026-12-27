#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 position[3];
    f32 unkC;
    f32 rotation;
    f32 scale;
} Struct_chweldarbossfusebox_marker;
void chweldarbossfusebox_spawnBreakEffects(s32);
void chweldarbossfusebox_spawnBeamEffect(Actor *);
void _subaddiefade_setColorFromIndex(Actor *);
void _chexploder_queueAtPosition(void *, void *, u32);
void actor_updateMarkerTransform(Actor *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);

typedef struct {
    f32 unk0[2];
} Struct_chweldarbossfusebox_49C;

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chweldarbossfusebox_actor345_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chweldarbossfusebox_actor345_eventHandler(Actor *actor, s32 event, volatile s32 arg2);
void chweldarbossfusebox_actor3AE_init(Actor *);
s32 chweldarbossfusebox_actor3AE_eventHandler(Actor *, ActorEventId, s16);
void chweldarbossfusebox_updatePath(Actor *this);
void func_8010A730(Actor *, GraphicsBuffers *);
void chweldarbossfusebox_actor46A_init(Actor *actor);
s32 chweldarbossfusebox_actor46A_eventHandler(s32 arg0, s32 arg1, s32 arg2);
void chweldarbossfusebox_spawnExplosion(s32 arg0);

s32 D_80800660_chweldarbossfusebox[4] = { 0x00130413, 0x000A00E6, 0x00166D60, 0x00020000 };

ActorData D_80800670_chweldarbossfusebox = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x345,
    /*0x4*/ 0x86C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chweldarbossfusebox_actor345_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chweldarbossfusebox_actor345_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808006B8_chweldarbossfusebox = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x3AE,
    /*0x4*/ 0x871,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chweldarbossfusebox_actor3AE_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chweldarbossfusebox_actor3AE_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800700_chweldarbossfusebox = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x46A,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chweldarbossfusebox_updatePath,
    /*0x14*/ func_8010A730,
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
    /*0x34*/ chweldarbossfusebox_actor46A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xE02,
    /*0x40*/ chweldarbossfusebox_actor46A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800748_chweldarbossfusebox[18] = {
    0x08100016, 0x0200001D, 0x09DD002D, 0x00FA012C, 0x001B003C, 0x0050000A, 0xFF060000, 0x000000FA,
    0x000A000A, 0x60020022, 0x01800200, 0x04000580, 0x00150000, 0x0099002A, 0x00190026, 0x01990200,
    0x00280600, 0x00000000,
};

Struct_chweldarbossfusebox_49C D_80800790_chweldarbossfusebox = { { 300.0f, 600.0f } };

s32 D_80800798_chweldarbossfusebox[2][3] = {
    { 192, 192, 255 },
    { 128, 128, 160 },
};

u32 D_808007B0_chweldarbossfusebox[3] = { 0x0013052E, 0x00166D60, 0x00020000 };

s32 D_808007BC_chweldarbossfusebox[10] = {
    0x001D09CD, 0x001BFF6A, 0xFF9C000E, 0x00500064, 0x00230066, 0x002B0080, 0x00990015, 0x00000080,
    0x00161200, 0x00000000,
};

ActorData* chweldarbossfusebox_actor345_getActorData()
{
    return &D_80800670_chweldarbossfusebox;
}

ActorData* chweldarbossfusebox_actor3AE_getActorData()
{
    return &D_808006B8_chweldarbossfusebox;
}

ActorData* chweldarbossfusebox_actor46A_getActorData()
{
    return &D_80800700_chweldarbossfusebox;
}

void chweldarbossfusebox_actor345_init(s32 arg0) {
    mapModel_setAppendageVisibility(2, flag_getValue(FLAG_18C_UNK));
    ml_vec3f_assign_value(arg0 + 4, -1800.0f, 1200.0f, -2200.0f);
    actor_updateMarkerTransform(arg0);
    _subaddiefade_setColorFromIndex(arg0);
    if (flag_getValue(FLAG_18C_UNK) != 0) {
        actor_mark_delete(arg0);
    }
}

void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);

s32 chweldarbossfusebox_actor345_eventHandler(Actor *actor, s32 event, volatile s32 arg2) {
    f32 position[3];

    switch (event) {
    case 5:
        ml_vec3f_copy(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], -400.0f);
        _chexploder_queueAtPosition(actor, position, 0xB);
        event_sendToActorsOfType(0x33D, 0xA, 0);
        break;
    case 0x90:
        chweldarbossfusebox_spawnExplosion(actor);
        break;
    default:
        return 0;
    }
    return 1;
}

void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setVerticalVelocityRange(Actor *, f32, f32);
void _chexploder_setParticleEffect(Actor *, s32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);

void chweldarbossfusebox_spawnExplosion(s32 arg0) {
    Actor *actor;
    actor = actorList_getFromMarker(event_getPointerArg());
    _chexploder_setVelocityRange(actor, 1800.0f, 2000.0f);
    _chexploder_setVerticalVelocityRange(actor, -1400.0f, -1200.0f);
    _chexploder_setParticleEffect(actor, 2, 1.5f);
    _subaddieaudioquick_playSound((Actor *)arg0, (f32 *)(arg0 + 4), D_80800660_chweldarbossfusebox);
    mapModel_setAppendageVisibility(2, 1);
}

void chweldarbossfusebox_actor3AE_init(Actor *this) {
    Struct_chweldarbossfusebox_marker spawn;

    mapModel_setAppendageVisibility(4, flag_getValue(FLAG_18C_UNK));
    ml_vec3f_assign_value(this->position, 0.0f, 4900.0f, -2300.0f);
    actor_updateMarkerTransform(this);
    _subaddiefade_setColorFromIndex(this);
    if (flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(this);
        return;
    }
    if (_subaddiemarker_findPoints(this, 0x320, 0x35, &spawn, 1)) {
        ml_vec3f_copy(&this->actorDataf[0], spawn.position);
    }
}

s32 chweldarbossfusebox_actor3AE_eventHandler(Actor *this, ActorEventId event, s16 arg2) {
    switch (event) {
        case 5:
            if (++this->unk6C_0 == 2) {
                _chexploder_queueAtPosition(this, this->position, 0xB);
                event_sendToActorsOfType(0x465, 7, 0);
                event_sendToActorsOfType(0x3B3, 0x4F, 0);
                chweldarbossfusebox_spawnBeamEffect(this);
                return 1;
            }
            break;
        case 0x90:
            chweldarbossfusebox_spawnBreakEffects(this);
            break;
        default:
            return 0;
    }
    return 1;
}

void chweldarbossfusebox_spawnBreakEffects(s32 arg0) {
    _chexploder_setParticleEffect(actorList_getFromMarker(event_getPointerArg()), 2, 1.5f);
    _subaddieaudioquick_playSound(arg0, arg0 + 4, D_80800660_chweldarbossfusebox);
    mapModel_setAppendageVisibility(4, 1);
}

s32 func_800BABB8(s32, f32 *, f32 *, f32, f32 *);

void chweldarbossfusebox_spawnBeamEffect(Actor *actor) {
    f32 position[3];
    ml_vec3f_copy(position, actor->actorDataf);
    position[1] += 400.0f;
    position[2] -= 100.0f;
    func_800BABB8(0, actor->actorDataf, position, 1.0f, D_80800748_chweldarbossfusebox);
}

void actor_setPathSpeed(Actor *, f32);

void chweldarbossfusebox_actor46A_init(Actor *actor) {
    f32 value;
    if (flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(actor);
        return;
    }
    if (actor->unk74_7 == 0x32) {
        actor->unk58 = 0.0f;
    } else {
        actor->unk58 = 0.5f;
    }
    if (actor->unk74_7 == 0x32) {
        value = 750.0f;
    } else {
        value = 700.0f;
    }
    actor_setPathSpeed(actor, value);
}

void chweldarbossfusebox_spawnPathParticles();
s32 main_getFrameCountBits(s32);
s32 actor_isAtPathEnd(Actor *);
s32 light_createNew(void);
void light_free(s32);
void light_setPosition(s32, f32[3]);
void light_setColors(s32, s32 *);
void light_setRange(s32, f32 *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);

void chweldarbossfusebox_updatePath(Actor *this) {
    f32 pos[3];
    Struct_chweldarbossfusebox_49C range;

    if (timer_reachedZero_dupe(&this->unk58)) {
        if (this->actorData[4] == 0) {
            range = D_80800790_chweldarbossfusebox;
            this->actorData[4] = light_createNew();
            light_setRange(this->actorData[4], range.unk0);
        }
        ml_vec3f_copy(pos, this->position);
        pos[2] += 200.0f;
        light_setPosition(this->actorData[4], pos);
        light_setColors(this->actorData[4], D_80800798_chweldarbossfusebox[main_getFrameCountBits(1)]);
        func_80105834(this);
        chweldarbossfusebox_spawnPathParticles(this);
        _subaddieaudioloop_update(this, this->position, 1, D_808007B0_chweldarbossfusebox);
        if (actor_isAtPathEnd(this)) {
            light_free(this->actorData[4]);
            this->actorData[4] = 0;
            event_sendToActorsOfType(0x3AE, 5, 0);
            actor_mark_delete(this);
        }
    }
}

s32 chweldarbossfusebox_actor46A_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xA) {
        func_80103110(arg0, 0x1);
        return 1;
    }
    return 0;
}

void chweldarbossfusebox_spawnPathParticles(s32 arg0) {
    if (main_getFrameCountBits(3) != 0) {
        particleEmitter_spawnFromCommands(arg0 + 4, 0, 0x3F800000, 2, D_808007BC_chweldarbossfusebox);
    }
}
