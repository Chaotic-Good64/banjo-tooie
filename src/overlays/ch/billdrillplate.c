#include "common.h"

// one entry per pair of maps: the plates are drilled in lowerMap, the plate above opens in upperMap
typedef struct {
    /* 0x00 */ u16 lowerMap;
    /* 0x02 */ u16 upperMap;
    /* 0x04 */ u16 height;
    /* 0x06 */ u16 modelId;
    /* 0x08 */ u16 openCamera;
    /* 0x0A */ u16 shakeCamera;
    /* 0x0C */ u16 flag;
    /* 0x0E */ u16 cutscene;
    /* 0x10 */ u16 linkedPropId;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
} Struct_chbilldrillplate_Map;

typedef struct {
    /* 0x00 */ s32 link[2];
    /* 0x08 */ f32 height;
} Struct_chbilldrillplate_Mem;

typedef struct {
    s32 unk0;
} Struct_chbilldrillplate_F24_arg2;

void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _chbounce_setSpawnYaw(f32);
void _chbounce_spawnFromActor(u16, s32);
void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
s32 _glcutDll_isCutsceneActive(u32);
void _glcutDll_startCutscene(s32, u32);
void _subaddieDll_updateMarkerTransform(Actor *);
s32 _subaddieDll_isPlayerTargetingActor(Actor *, s32);
s32 _subaddieDll_offsetBoundsIfNotTargeted(Actor *, s32);
void _subaddieDll_offsetActorVerticalBounds(Actor *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddiefade_setColorFromIndex(Actor *);
void _subaddiefade_startFadeOut(Actor *);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, f32 *);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
void _subaddielink_init(s32 *);
void _subaddielink_setMarker(s32 *, ActorMarker *);
s32 _subaddielink_isValid(s32 *);
Actor *_subaddielink_getActor(s32 *);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
void actor_mark_delete(Actor *);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
s32 camShake_play(s32, f32, f32);
void event_setVector(f32 *);
void *event_getPointerArg(void);
void func_80101FDC(Actor *, u32);
void actor_updateMarkerTransform(Actor *);
void func_80103110(Actor *, u32);
s32 func_80103140(Actor *, u32, u16);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void actor_disableMarkerCollision(Actor *);
void actor_enableMarkerCollision(Actor *);
s32 map_getCurrent(void);
f32 ml_normalizeAngle_f(f32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_fBounded(f32, f32);
s32 rand_percentChance(f32);
void rumble_playEven(s32, f32, f32);
void soundEffect_play(s32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);

void chbilldrillplate_updateGroup(Actor *);
Actor *chbilldrillplate_spawnPlates(Actor *);
void chbilldrillplate_startEvent(Actor *);
s32 chbilldrillplate_findGround(Actor *, f32 *, f32);
Struct_chbilldrillplate_Map *chbilldrillplate_findLowerMap(void);
Struct_chbilldrillplate_Map *chbilldrillplate_findUpperMap(void);

void chbilldrillplate_actor3DC_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chbilldrillplate_actor3DC_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chbilldrillplate_actor3DC_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chbilldrillplate_actor3DD_update(Actor *actor);
void chbilldrillplate_actor3DD_draw(Actor *actor, GraphicsBuffers *arg1);
void chbilldrillplate_actor3DD_init(Actor *actor);
s32 chbilldrillplate_actor3DD_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chbilldrillplate_actor3DE_update(Actor *actor);
void chbilldrillplate_actor3DE_init(Actor *actor);
s32 chbilldrillplate_actor3DE_eventHandler(Actor *actor, s32 arg1, Struct_chbilldrillplate_F24_arg2 arg2);

Struct_chbilldrillplate_Map D_808010A0_chbilldrillplate[3] = {
    { 262, 257, 1000, 0x7A8, 9, 25, 450, 61, 0, 1, 0 },
    { 270, 267, 420, 0x7A9, 7, 8, 451, 62, 528, 0, 1 },
    { 265, 263, 700, 0x7A9, 14, 12, 452, 63, 688, 0, 0 },
};

ActorData D_808010DC_chbilldrillplate = {
    /*0x0*/ 0xA2,
    /*0x2*/ 0x3DC,
    /*0x4*/ 0x79F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbilldrillplate_actor3DC_update,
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
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbilldrillplate_actor3DC_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC10,
    /*0x40*/ chbilldrillplate_actor3DC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80801124_chbilldrillplate = {
    /*0x0*/ 0xA3,
    /*0x2*/ 0x3DD,
    /*0x4*/ 0x7A9,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbilldrillplate_actor3DD_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chbilldrillplate_actor3DD_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chbilldrillplate_actor3DD_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC12,
    /*0x40*/ chbilldrillplate_actor3DD_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080116C_chbilldrillplate = {
    /*0x0*/ 0xA4,
    /*0x2*/ 0x3DE,
    /*0x4*/ 0x7AD,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbilldrillplate_actor3DE_update,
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
    /*0x34*/ chbilldrillplate_actor3DE_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC12,
    /*0x40*/ chbilldrillplate_actor3DE_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808011B4_chbilldrillplate[4] = { 0x00130632, 0x000D00F3, 0x010C0016, 0x61A80000 };
s32 D_808011C4_chbilldrillplate[4] = { 0x00130633, 0x000D00F3, 0x010C0016, 0x61A80000 };
s32 D_808011D4_chbilldrillplate[3] = { 0x001304A1, 0x000D00F3, 0x010C0000 };
s32 D_808011E0_chbilldrillplate[4] = { 0x001304A0, 0x000D00C0, 0x00D90018, 0x00020000 };

s32 D_808011F0_chbilldrillplate[12] = {
    0x001D09DD, 0x0020C0C0, 0xC0800016, 0x00080022, 0x01330166, 0x01CC0233, 0x00150000, 0x0099002B,
    0x01000133, 0x002D00C8, 0x012C011A, 0x00000000,
};

s32 D_80801220_chbilldrillplate[5] = { 0x00130628, 0x000D00F3, 0x010C0002, 0x00166D60, 0x00000000 };
s32 D_80801234_chbilldrillplate[4] = { 0x001304C8, 0x000D00D9, 0x00F30018, 0x00020000 };

s32 D_80801244_chbilldrillplate[12] = {
    0x001D09DD, 0x0020C0C0, 0xC0800016, 0x00080022, 0x01330166, 0x01CC0233, 0x00150000, 0x0099002B,
    0x01000133, 0x002D00C8, 0x012C011A, 0x00000000,
};

ActorData* chbilldrillplate_actor3DC_getActorData()
{
    return &D_808010DC_chbilldrillplate;
}

ActorData* chbilldrillplate_actor3DD_getActorData()
{
    return &D_80801124_chbilldrillplate;
}

ActorData* chbilldrillplate_actor3DE_getActorData()
{
    return &D_8080116C_chbilldrillplate;
}

void chbilldrillplate_actor3DC_init(Actor *actor) {
    f32 direction;

    if (flag_getValue(chbilldrillplate_findLowerMap()->flag) != 0) {
        actor_mark_delete(actor);
        return;
    }
    _subaddiefade_setColorFromIndex(actor);
    if (rand_percentChance(0.5f) != 0) {
        direction = -1.0f;
    } else {
        direction = 1.0f;
    }
    actor->actorDataf[4] = direction * 200.0f;
}

void chbilldrillplate_actor3DC_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[5])) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808011B4_chbilldrillplate);
                actor->actorDataf[5] = 0.4f;
            }
            actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + time_getDelta() * 600.0f);
            actor->position[1] += time_getDelta() * 50.0f;
            if (_subaddieDll_offsetBoundsIfNotTargeted(actor, 0xB)) {
                _chbounce_setSpawnYaw(actor->rotation[1]);
                _chbounce_spawnFromActor(0x1B, (s32) actor);
                func_80101FDC(actor, 3);
                actor_disableMarkerCollision(actor);
                actor_disableCollision(actor);
                _subaddieaudioquick_playSound(actor, actor->position, D_808011B4_chbilldrillplate);
                actor->actorDataf[6] = 1.2f;
            }
            break;
        case 3:
            actor->rotation[0] = ml_normalizeAngle_f(actor->rotation[0] + time_getDelta() * actor->actorDataf[4]);
            if (timer_reachedZero(&actor->actorDataf[6])) {
                chbilldrillplate_updateGroup(actor);
            }
            if (!actor->unk7A_3) {
                _subaddiefade_startFadeOut(actor);
                func_80101FDC(actor, 4);
                func_80103110(actor, 0);
            }
            break;
    }
}

s32 chbilldrillplate_actor3DC_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3F:
            if (_subaddieDll_isPlayerTargetingActor(actor, *(s32 *)&arg2)) {
                func_80103110(actor, 1);
                func_80101FDC(actor, 2);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chbilldrillplate_updateGroup(Actor *actor) {
    Actor *plates[4];
    s32 i;
    s32 count;
    s32 remaining;
    Struct_chbilldrillplate_Map *info;

    count = _subaddiefind_findActorsByPropId(0x3DC, plates, 4);
    remaining = count;
    for (i = 0; i < count; i++) {
        if ((s32)plates[i]->unk70_10 >= 3) {
            remaining--;
        }
    }
    if (remaining == 3 || remaining == 0) {
        info = chbilldrillplate_findLowerMap();
        if (remaining == 0) {
            flag_setValueTrue(info->flag);
        }
        _glcutDll_startCutscene(info->upperMap, info->cutscene);
    }
}

void chbilldrillplate_actor3DD_init(Actor *actor) {
    Struct_chbilldrillplate_Map *info = chbilldrillplate_findUpperMap();
    Struct_chbilldrillplate_Mem *mem = actor_getAdditionalMem(actor, 0);

    actor->actorDataf[7] = 600.0f;
    actor->actorDataf[4] = actor->position[1];
    actor->position[1] += info->height;
    _subaddielink_init(mem->link);
    _subaddiefade_setColorFromIndex(actor);
    if (info->linkedPropId != 0) {
        mem->height = 25.0f;
    }
}

void chbilldrillplate_actor3DD_update(Actor *actor) {
    Struct_chbilldrillplate_Mem *mem;
    f32 floor;
    f32 delta;
    f32 position[3];
    s32 i;
    s32 emitter;
    Actor *linked;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (!actor->unk64_20) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808011C4_chbilldrillplate);
                actor->unk64_20 = TRUE;
            }
            _subaddieDll_offsetActorVerticalBounds(actor, 8);
            if (_subaddielink_isValid(mem->link)) {
                _subaddieDll_offsetActorVerticalBounds(_subaddielink_getActor(mem->link), 8);
            }
            if (timer_reachedZero(&actor->unk58)) {
                chbilldrillplate_startEvent(actor);
                func_80101FDC(actor, 4);
            }
            break;
        case 3:
            if (!actor->unk64_20) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808011C4_chbilldrillplate);
                actor->unk64_20 = TRUE;
            }
            if (timer_reachedZero(&actor->actorDataf[6])) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808011D4_chbilldrillplate);
            }
            _subaddieDll_offsetActorVerticalBounds(actor, 8);
            if (_subaddielink_isValid(mem->link)) {
                _subaddieDll_offsetActorVerticalBounds(_subaddielink_getActor(mem->link), 8);
            }
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 1);
                func_80103110(actor, 0);
            }
            break;
        case 4:
            delta = time_getDelta();
            actor->position[1] -= actor->actorDataf[7] * delta;
            actor->actorDataf[7] += 2500.0f * delta;
            chbilldrillplate_findGround(actor, &floor, actor->actorDataf[7] * delta);
            if (actor->position[1] < floor) {
                actor->position[1] = floor;
                actor->actorDataf[7] = 600.0f;
                _subaddieaudioquick_playSound(actor, actor->position, D_808011E0_chbilldrillplate);
                emitter = func_800B53A4(8);
                for (i = 0; i != 8; i++) {
                    ml_vec3f_copy(position, actor->position);
                    ml_translateAngleDist(position, i * 45.0f, rand_fBounded(100.0f, 120.0f));
                    func_800BABB8(emitter, position, actor->position, 1.5f, D_808011F0_chbilldrillplate);
                }
                camShake_play(0, 30.0f, 0.9f);
                rumble_playEven(0, 2.0f, 0.3f);
                func_80101FDC(actor, 5);
                func_80103110(actor, 0);
            }
            if (_subaddielink_isValid(mem->link)) {
                linked = _subaddielink_getActor(mem->link);
                linked->position[1] = actor->position[1] + mem->height;
                actor_updateMarkerTransform(linked);
            }
            break;
    }
}

s32 chbilldrillplate_actor3DD_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x49) {
        Struct_chbilldrillplate_Map *info = chbilldrillplate_findUpperMap();

        if (arg2 == info->cutscene) {
            func_80103110(actor, 1);
            if (flag_getValue(info->flag)) {
                func_80101FDC(actor, 2);
                actor->unk58 = 1.0f;
                soundEffect_play(0x10);
                actor = chbilldrillplate_spawnPlates(actor);
                actor->actorData[5] = FALSE;
                _capod_entrypoint_13(actor->marker, NULL, info->openCamera, 0x900);
            } else {
                actor->actorData[5] = TRUE;
                actor->actorDataf[6] = 0.5f;
                func_80101FDC(actor, 3);
                actor->unk58 = 1.0f;
                _capod_entrypoint_13(actor->marker, NULL, info->shakeCamera, 0x900);
            }
            return 1;
        }
    }
    if (arg1 == 0x95) {
        Struct_chbilldrillplate_Mem *mem = actor_getAdditionalMem(actor, 0);
        Struct_chbilldrillplate_Map *info = chbilldrillplate_findUpperMap();
        Actor *linked;

        if (info->unk12) {
            _subaddieDll_updateMarkerTransform(actor);
        }
        func_80103140(actor, info->modelId, actor->marker->unk16);
        _subaddielink_init(mem->link);
        if (info->linkedPropId) {
            linked = _subaddiefind_findNearestActor(actor->position, info->linkedPropId, -1, NULL);
            if (linked != NULL) {
                _subaddielink_setMarker(mem->link, linked->marker);
            }
        }
        if (!_glcutDll_isCutsceneActive(info->cutscene)) {
            if (flag_getValue(info->flag)) {
                actor->actorData[5] = FALSE;
                actor->position[1] = actor->actorDataf[4];
            } else {
                actor->actorData[5] = TRUE;
            }
        }
        linked = _subaddielink_getActor(mem->link);
        if (linked != NULL) {
            linked->position[1] = actor->position[1] + mem->height;
            actor_updateMarkerTransform(linked);
        }
    }
    return 0;
}

void chbilldrillplate_actor3DD_draw(Actor *actor, GraphicsBuffers *arg1) {
    s32 visible;

    if (chbilldrillplate_findUpperMap()->unk13 != 0) {
        visible = FALSE;
    } else {
        visible = actor->actorData[5];
    }
    modelRender_setAppendageVisibility(1, visible);
    func_80101870(actor, arg1);
}

Actor *chbilldrillplate_spawnPlates(Actor *actor) {
    switch (map_getCurrent()) {
        case 0x101: {
            f32 position[3];

            ml_vec3f_assign_value(position, 180.0f, 480.0f, 180.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, -180.0f, 480.0f, 180.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, 180.0f, 480.0f, -180.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, -180.0f, 480.0f, -180.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            break;
        }
        case 0x107: {
            f32 position[3];

            ml_vec3f_assign_value(position, 130.0f, 20.0f, 130.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, -130.0f, 20.0f, 130.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, 130.0f, 20.0f, -130.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            ml_vec3f_assign_value(position, -130.0f, 20.0f, -130.0f);
            ml_vec3f_add(position, actor->position);
            func_80108528(0x473, position, 0, &actor);
            break;
        }
    }
    return actor;
}

void chbilldrillplate_startEvent(Actor *actor) {
    f32 sp2C[3];
    f32 sp20[3];

    switch (map_getCurrent()) {
        case 0x101:
            ml_vec3f_assign_value(sp2C, 180.0f, 680.0f, 180.0f);
            ml_vec3f_add(sp2C, actor->position);
            event_setVector(sp2C);
            event_sendToActorsOfType(0x473, 5, 0);
            _subaddieaudioquick_playSound(actor, sp2C, D_80801220_chbilldrillplate);
            break;
        case 0x107:
            ml_vec3f_assign_value(sp20, 130.0f, 220.0f, 130.0f);
            ml_vec3f_add(sp20, actor->position);
            event_setVector(sp20);
            event_sendToActorsOfType(0x473, 5, 0);
            _subaddieaudioquick_playSound(actor, sp20, D_80801220_chbilldrillplate);
            break;
    }
}

s32 chbilldrillplate_findGround(Actor *actor, f32 *arg1, f32 arg2) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    s32 r;

    ml_vec3f_copy(a, actor->position);
    ml_vec3f_copy(b, actor->position);
    a[1] += 20.0f + arg2;
    b[1] -= 20.0f;
    actor_disableMarkerCollision(actor);
    r = collision_findLineHit(a, b, c, 0x20020) ? 1 : 0;
    actor_enableMarkerCollision(actor);
    if (r) {
        *arg1 = b[1];
    }
    return r;
}

void chbilldrillplate_actor3DE_init(Actor *actor) {
    if (flag_getValue(chbilldrillplate_findLowerMap()->flag) != 0) {
        actor_mark_delete(actor);
        return;
    }
    _subaddiefade_setColorFromIndex(actor);
}

void chbilldrillplate_actor3DE_update(Actor *actor) {
    f32 sp7C[3];
    f32 sp70[3];
    s32 emitter;
    s32 i;

    if (actor->unk70_10 == 2 && timer_reachedZero(&actor->unk58)) {
        ml_vec3f_copy(sp7C, actor->position);
        sp7C[1] -= 150.0f;
        _subaddieaudioquick_playSound(actor, actor->position, D_80801234_chbilldrillplate);
        emitter = func_800B53A4(5);
        for (i = 0; i != 5; i++) {
            ml_vec3f_copy(sp70, actor->position);
            ml_translateAngleDist(sp70, i * 72.0f, rand_fBounded(100.0f, 120.0f));
            func_800BABB8(emitter, sp70, sp7C, 1.4f, D_80801244_chbilldrillplate);
        }
        _chexploder_queueAtPosition(actor, sp7C, 8);
    }
}

s32 chbilldrillplate_actor3DE_eventHandler(Actor *actor, s32 arg1, Struct_chbilldrillplate_F24_arg2 arg2) {
    switch (arg1) {
        case 0x95:
            if (flag_getValue(chbilldrillplate_findLowerMap()->flag)) {
                func_80101FDC(actor, 2);
                actor->unk58 = 0.16f;
                func_80103110(actor, 1);
            }
            break;
        case 0x90:
            _chexploder_setVelocityRange(actorList_getFromMarker(event_getPointerArg()), 500.0f, 600.0f);
            break;
        default:
            return 0;
    }
    return 1;
}

Struct_chbilldrillplate_Map *chbilldrillplate_findLowerMap(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 3; i++) {
        if (map == D_808010A0_chbilldrillplate[i].lowerMap) {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}

Struct_chbilldrillplate_Map *chbilldrillplate_findUpperMap(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 3; i++) {
        if (map == D_808010A0_chbilldrillplate[i].upperMap) {
            return &D_808010A0_chbilldrillplate[i];
        }
    }
    return NULL;
}
