#include "common.h"
#include "gameflags.h"
#include "props.h"

typedef struct {
    u8 pad0[0x18];
    u8 unk18;
    u8 pad19[0x3];
    u8 unk1C;
} Struct_factory_prop_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chfactoryprop_214_arg2;

typedef struct {
    u8 pad0[0xF];
    u8 alpha;
} Struct_chfactoryprop_vtx;

void actor_enableMarkerCollision();
void activePlayer_getCoords(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void activePlayer_getPendingCoords(f32* arg0);
void ml_translateAngleDist(f32 *, f32, f32);
void activePlayer_setPendingCoords(f32[3]);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
void sfxsource_setVolume(u8, s32);
int func_800DB9B0(void);
u32 character_getActiveIndex(void);
s32 character_getFloorProperties(s32);
void camera_getCoords(f32[3]);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_setPitch(u8, f32);
s32 timer_countDownRepeating(f32 *, f32);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
f32 rand_fBounded(f32, f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundListPitch(f32);
void ml_vec3f_copy(f32 *, f32 *);
s32 map_getCurrent(void);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
f32 ml_moveTowards_f(f32, f32, f32);
s32 _chfactoryprop_updateVertexAlpha();
s32 _glcutDll_isSpecialCutsceneActive(void);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_6(s32, f32);

void chfactoryprop_pushPlayer(Actor *actor);
void chfactoryprop_updateWindSound(Actor *actor);
void chfactoryprop_updateAmbientSound(Actor *actor);

void chfactoryprop_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfactoryprop_actor3B2_free(Struct_factory_prop_arg0 *arg0);
void chfactoryprop_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactoryprop_updateEvent(Actor *this, s32 event, Struct_chfactoryprop_214_arg2 arg2);
void _chdoor_update(Actor *);
void chfactoryprop_actor4FE_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800C20_chfactoryprop = {
    /*0x0*/ 0x317,
    /*0x2*/ 0x3B2,
    /*0x4*/ 0x744,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactoryprop_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1400,
    /*0x28*/ chfactoryprop_actor3B2_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryprop_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ chfactoryprop_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800C68_chfactoryprop = {
    /*0x0*/ 0x318,
    /*0x2*/ 0x3B3,
    /*0x4*/ 0x745,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactoryprop_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryprop_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ chfactoryprop_updateEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800CB0_chfactoryprop = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x4FE,
    /*0x4*/ 0x887,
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
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactoryprop_actor4FE_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800CF8_chfactoryprop[4] = { 0x001304A3, 0x000A00CC, 0x00020014, 0x00000000 };
s16 D_80800D08_chfactoryprop[6] = { 0x0206, 0x0013, 0x0635, 0x0002, 0x0003, 0x0000 };
s16 D_80800D14_chfactoryprop[8] = { 774, 19, 1023, 29, 30, 2, 17, 0 };
s16 D_80800D24_chfactoryprop[8] = { 0x0206, 0x0013, 0x04BF, 0x000A, 0x00B3, 0x0002, 0x0003, 0x0000 };
s32 D_80800D34_chfactoryprop[1] = { 0 };

ActorData* chfactoryprop_actor3B2_getActorData()
{
    return &D_80800C20_chfactoryprop;
}

ActorData* chfactoryprop_actor3B3_getActorData()
{
    return &D_80800C68_chfactoryprop;
}

ActorData* chfactoryprop_actor4FE_getActorData()
{
    return &D_80800CB0_chfactoryprop;
}

void chfactoryprop_init(Actor *arg0) {
    (*(f32 *)((s8 *)(arg0) + 0x34)) = 1.0f;
    (*(f32 *)((s8 *)(arg0) + 0x24)) = 1.0f;
    _subaddiefade_setColorFromIndex(arg0);
    actor_enableMarkerCollision(arg0);
    (*(f32 *)((s8 *)(arg0) + 0x44)) = 30.0f;
}

void chfactoryprop_update(Actor *arg0) {
    f32 sp24;

    sp24 = time_getDelta();
    if (arg0->actorDataf[4] > 0.0f) {
        if (arg0->unk6C_9 == 0x3B2) {
            chfactoryprop_updateWindSound(arg0);
        } else {
            chfactoryprop_updateAmbientSound(arg0);
        }
    } else {
        _subaddieaudioloop_freeActorSource(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + arg0->actorDataf[4] * sp24);
        chfactoryprop_pushPlayer(arg0);
        break;
    case 2:
        arg0->actorDataf[4] = ml_moveTowards_f(arg0->actorDataf[4], 0.0f, 40.0f * sp24);
        arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + arg0->actorDataf[4] * sp24);
        if (arg0->actorDataf[4] == 0.0f) {
            func_80101FDC(arg0, 3);
        }
        break;
    }
    if (actor_getGlidOwner(arg0)) {
        _glid_applyRangeCallbacks(actor_getGlidOwner(arg0), 1, _chfactoryprop_updateVertexAlpha, arg0->marker);
    }
}

void chfactoryprop_actor3B2_free(Struct_factory_prop_arg0 *arg0) {
    arg0->unk18 = _subaddieaudioloop_freeSource(arg0->unk18);
    arg0->unk1C = _subaddieaudioloop_freeSource(arg0->unk1C);
}

s32 chfactoryprop_updateEvent(Actor *this, s32 event, Struct_chfactoryprop_214_arg2 arg2) {
    switch (event) {
        case 0x49:
            if (!_glcutDll_isCutsceneActive(0x45)) {
                return 0;
            }
            func_80101FDC(this, 2);
            if (this->unk6C_9 == 0x3B2) {
                _capod_entrypoint_13(this->marker, 0, 3, 0x2910);
            }
            break;
        case 0x4F:
            func_80101FDC(this, 2);
            break;
        case 0x95:
            ((Struct_factory_prop_arg0 *)this)->unk1C = 0;
            ((Struct_factory_prop_arg0 *)this)->unk18 = 0;
            if (flag_getValue(FLAG_18C_UNK) && !_glcutDll_isCutsceneActive(0x45) && !_glcutDll_isSpecialCutsceneActive()) {
                func_80101FDC(this, 3);
                *(f32 *)((u8 *)this + 0x28) = 0.0f;
            } else {
                *(f32 *)((u8 *)this + 0x28) = 400.0f;
                *(f32 *)((u8 *)this + 0x2C) = 0.0f;
            }
            break;
    }
    return 0;
}

void chfactoryprop_pushPlayer(Actor *actor) {
    f32 sp4C[3];
    f32 position[3];
    f32 offset;
    f32 force;
    f32 delta;
    s32 isLoud;
    s32 pitch;

    if (actor->unk6C_9 == 0x3B2) {
        activePlayer_getCoords(position);
        if (position[2] > 1700.0f || position[2] < -1700.0f) {
            return;
        }
        offset = position[0] - actor->position[0];
        if (offset <= -100.0f) {
            force = ml_map_f(offset, -500.0f, -100.0f, 0, 800.0f);
        } else {
            force = ml_map_f(offset, -100.0f, 4000.0f, 800.0f, 0.0f);
        }
        delta = time_getDelta();
        actor->actorDataf[5] = ml_moveTowards_f(actor->actorDataf[5], 0.0f, delta * 400.0f);
        if (position[0] < 1300.0f && position[0] > 0.0f && position[1] < actor->position[1]) {
            actor->actorDataf[5] = 600.0f;
        }
        activePlayer_getPendingCoords(sp4C);
        ml_translateAngleDist(sp4C, 90.0f, (actor->actorDataf[5] + force) * delta);
        activePlayer_setPendingCoords(sp4C);
        isLoud = actor->actorDataf[5] + force > 0.3f * 800.0f;
        if (isLoud || (!isLoud && ((Struct_factory_prop_arg0 *)actor)->unk1C)) {
            pitch = ml_map_f(actor->actorDataf[5] + force, 0.0f, 800.0f, 8000.0f, 22000.0f);
            ((Struct_factory_prop_arg0 *)actor)->unk1C = _subaddieaudioloop_setActive(((Struct_factory_prop_arg0 *)actor)->unk1C, position, isLoud, D_80800CF8_chfactoryprop, actor->unk70_0);
            if (((Struct_factory_prop_arg0 *)actor)->unk1C) {
                sfxsource_setVolume(((Struct_factory_prop_arg0 *)actor)->unk1C, pitch);
            }
        }
    }
}

void chfactoryprop_updateVertexAlpha(s32 arg0, s32 arg1, Struct_chfactoryprop_vtx *verts, s32 count, ActorMarker *marker) {
    u8 alpha;
    Struct_chfactoryprop_vtx *end;

    alpha = ml_mapEaseInOut_f(actorList_getFromMarker(marker)->actorDataf[4], 0.0f, 160.0f, 0, 64.0f);
    end = count + verts;
    for (; verts < end; verts++) {
        verts->alpha = alpha;
    }
}

void chfactoryprop_updateWindSound(Actor *actor) {
    f32 volume;
    f32 position[3];
    f32 offset;
    s32 pad;
    s32 pitch;
    s32 floor;

    if (!func_800DB9B0()) {
        floor = character_getFloorProperties(character_getActiveIndex());
        activePlayer_getCoords(position);
        if (floor & 0x08000000) {
            actor->actorDataf[7] = 0.3f;
        } else if (floor & 0x30000000) {
            actor->actorDataf[7] = ml_map_f(position[2], -1200.0f, -2400.0f, 1.0f, 0.3f);
        } else {
            actor->actorDataf[7] = 1.0f;
        }
    } else {
        actor->actorDataf[7] = 1.0f;
        camera_getCoords(position);
    }
    actor->actorDataf[3] = ml_moveTowards_f(actor->actorDataf[3], actor->actorDataf[7], time_getDelta());
    offset = actor->position[0] - position[0];
    if (offset < 0.0f) {
        pitch = ml_map_f(offset, 0.0f, -8000.0f, 32767.0f, 14000.0f);
    } else {
        pitch = ml_map_f(offset, 0.0f, 2000.0f, 32767.0f, 0);
    }
    if (!actor->unk5F) {
        actor->unk5F = sfxsource_playSoundList(0, actor->position, D_80800D08_chfactoryprop);
    }
    volume = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 400.0f, 0.4f, 1.0f);
    pitch *= actor->actorDataf[3] * ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 400.0f, 0.4f, 1.0f);
    sfxsource_setPitch(actor->unk5F, volume);
    sfxsource_setVolume(actor->unk5F, pitch);
    sfxsource_playSoundList(actor->unk5F, actor->position, NULL);
    if (timer_countDownRepeating(&actor->actorDataf[6], ml_map_f(actor->actorDataf[4], 0.0f, 400.0f, 0.8f, 0.3f)) && actor->actorDataf[4] > 80.0f && pitch != 0) {
        if (!((Struct_factory_prop_arg0 *)actor)->unk18) {
            ((Struct_factory_prop_arg0 *)actor)->unk18 = _subaddieaudioquick_newSoundSource(actor, actor->position);
        }
        volume = ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 400.0f, 0.2f, 0.5f) + rand_fBounded(-0.05f, 0.05f);
        sfxsource_setSoundListVolume(actor->actorDataf[3] * pitch);
        sfxsource_setSoundListPitch(volume);
        sfxsource_playSoundList(((Struct_factory_prop_arg0 *)actor)->unk18, actor->position, D_80800D14_chfactoryprop);
    }
}

void chfactoryprop_updateAmbientSound(Actor *actor) {
    f32 position[3];
    f32 listener[3];
    f32 offset;
    s32 pitch;

    if (!func_800DB9B0()) {
        activePlayer_getCoords(listener);
    } else {
        camera_getCoords(listener);
    }
    ml_vec3f_copy(position, actor->position);
    position[0] = listener[0];
    if (!actor->unk5F) {
        actor->unk5F = sfxsource_playSoundList(0, position, D_80800D24_chfactoryprop);
    }
    switch (map_getCurrent()) {
        case 0x10F:
            offset = -1200.0f - listener[0];
            if (offset < 0.0f) {
                pitch = ml_map_f(offset, 0.0f, -800.0f, 20000.0f, 0);
            } else {
                pitch = 20000;
            }
            break;
        case 0x110:
            offset = actor->position[1] - listener[1];
            if (offset > 0.0f) {
                pitch = ml_map_f(offset, 0.0f, 4000.0f, 20000.0f, 0);
            } else {
                pitch = 20000;
            }
            break;
    }
    pitch *= ml_mapEaseInOut_f(actor->actorDataf[4], 0.0f, 400.0f, 0.4f, 1.0f);
    sfxsource_setVolume(actor->unk5F, pitch);
    sfxsource_playSoundList(actor->unk5F, position, NULL);
}

void chfactoryprop_actor4FE_init(s32 arg0) {
    actor_enableMarkerCollision();
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 200.0f, 0x20, 0x18C) != 0) {
        _chdoormake_entrypoint_6(arg0, 2.25f);
        _chdoormake_entrypoint_12(arg0, 0, 0x45);
        _chdoormake_setPreset(arg0, 0xC);
    }
    if ((flag_getValue(FLAG_18C_UNK) != 0) && (_glcutDll_isCutsceneActive(0x45) == 0)) {
        actor_mark_delete(arg0);
    }
}
