#include "common.h"
#include "gameflags.h"

typedef struct {
    /* 0x0 */ u8 ghostRowInterval;
    /* 0x1 */ u8 speed;
} Stage_chtoxicroombits;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
} EventArg_chtoxicroombits;

typedef struct {
    f32 v[3];
} Vec3f_chtoxicroombits;

Actor *actorList_getFromMarker(ActorMarker *);
Actor *actor_spawnWithYaw_f32(u32, f32 *, s32);
ActorMarker *collectable_getMarkerForJiggy(s32, s32);
f32 func_800138D0(f32);
f32 actor_getModelRadius(Actor *);
f32 actor_getModelHeight(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 mlAbsF(f32);
f32 time_getDelta(void);
f32 timer_countUp(f32 *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32 *);
s32 collectable_isSpawned(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_80103140(Actor *, u32, u16);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 timer_reachedZero_dupe(f32 *);
void *asset_load(s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_19(f32 *);
void _chmrtannoy_playAlarmSound(void);
void _chskeletonexplode_spawnAtActorPosition(Actor *, f32 *);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioloop_setVolume(Actor *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
void actor_mark_delete(Actor *);
void actorMarker_mark_delete(ActorMarker *);
void camera_getCoords(f32 *);
void character_getCoords(s32, f32 *);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
void func_80101870(Actor *, GraphicsBuffers *);
void func_80108B04(Actor *, u32);
void actor_addFlags(Actor *, s32);
void meter_startAirDrain(s32);
void func_800DF830(s32);
void draw_setRenderMode(u32);
void draw_drawScaledImageAtPosition(GraphicsBuffers *, void *, s32, s32, f32 *, f32 *);
void character_addVelocityToPosition(s32, f32 *);
void func_800FC6B0(s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);

f32 chtoxicroombits_getSpeed(void);
s32 chtoxicroombits_getStage(void);
s32 chtoxicroombits_addTrackVelocity(Actor *);
void chtoxicroombits_setStage(s32);
void chtoxicroombits_queueGhostRow(Actor *, s32);

void func_80105834(Actor *);
void chtoxicroombits_actor3EA_draw(Actor *actor, GraphicsBuffers *gfx);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtoxicroombits_actor3EA_eventHandler(Actor *actor, u32 event, EventArg_chtoxicroombits arg2);
void chtoxicroombits_update(Actor *actor);
void chtoxicroombits_actor3EB_draw(Actor *actor, GraphicsBuffers *gfx);
void chtoxicroombits_init(Actor *this);
s32 chtoxicroombits_eventHandler(Actor *actor, u32 event, s32 arg2);

Vec3f_chtoxicroombits D_80800F00_chtoxicroombits = { { -400.0f, 400.0f, 2000.0f } };

s32 D_80800F0C_chtoxicroombits[18] = {
    0x001D09DD, 0x002B0800, 0x0C000022, 0x02000280, 0x08000A00, 0x0015000C, 0x00990019, 0x00000007,
    0x002C0000, 0x0000FF38, 0x00000064, 0xFF9C0020, 0xA0A0A080, 0x000AFFEC, 0xFFCEFFEC, 0x00140032,
    0x00140016, 0x00040000,
};

s32 D_80800F54_chtoxicroombits[19] = {
    0x001D09DD, 0x002B0500, 0x07000022, 0x02000280, 0x14001E00, 0x0015000C, 0x00990019, 0x00000007,
    0x002C0000, 0x0000FF38, 0x00000064, 0xFF9C001F, 0x00FF0A00, 0x5002000A, 0xFFECFFCE, 0xFFEC0014,
    0x00320014, 0x00160004, 0x00000000,
};

s32 D_80800FA0_chtoxicroombits[4] = { 0x001304A0, 0x00166D60, 0x000100C8, 0x17700000 };

ActorData D_80800FB0_chtoxicroombits = {
    /*0x0*/ 0x10E,
    /*0x2*/ 0x3EA,
    /*0x4*/ 0x884,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ chtoxicroombits_actor3EA_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2080,
    /*0x26*/ 0x44,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x800,
    /*0x40*/ chtoxicroombits_actor3EA_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Stage_chtoxicroombits D_80800FF8_chtoxicroombits[6] = {
    { 4, 75 },
    { 3, 68 },
    { 2, 61 },
    { 2, 54 },
    { 1, 47 },
    { 1, 40 },
};

u32 D_80801004_chtoxicroombits[3] = { 0x00130527, 0x000103E8, 0x0FA00000 };
Vec3f_chtoxicroombits D_80801010_chtoxicroombits = { { -400.0f, 395.0f, -2000.0f } };
Vec3f_chtoxicroombits D_8080101C_chtoxicroombits = { { 0.0f, 0.0f, 0.0f } };
f32 D_80801028_chtoxicroombits[3] = { -400.0f, 397.0f, 2000.0f };

ActorData D_80801034_chtoxicroombits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x3EB,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtoxicroombits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtoxicroombits_actor3EB_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtoxicroombits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chtoxicroombits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chtoxicroombits_actor3EA_eventHandler(Actor *actor, u32 event, EventArg_chtoxicroombits arg2) {
    Vec3f_chtoxicroombits spawnPosition;

    switch (event) {
        case 0x40: {
            f32 *position = actor->position;

            _subaddieaudioquick_playSound(actor, position, D_80800FA0_chtoxicroombits);
            if (actor->marker->unk14 == 0x884) {
                particleEmitter_spawnFromCommands(position, NULL, 1.0f, 5, D_80800F54_chtoxicroombits);
                if (!flag_getValue(FLAG_1BD_UNK)) {
                    flag_setValueTrue(FLAG_1BD_UNK);
                    func_80108B04(actor, 0);
                    event_sendToActorsOfType(0x3A7, 0xA, 1);
                    event_sendToActorsOfType(0x3EB, 0x34, 0);
                }
            } else {
                particleEmitter_spawnFromCommands(position, NULL, 1.0f, 5, D_80800F0C_chtoxicroombits);
                if (!collectable_isSpawned(0x38, 1)) {
                    chtoxicroombits_setStage(chtoxicroombits_getStage() - 1);
                    if (chtoxicroombits_getStage() == 0) {
                        func_800FC6B0(0x10);
                        collectable_spawnItem(0x38, 1, position, 5, NULL);
                        event_sendToActorsOfType(0x3EB, 0x34, 1);
                    } else {
                        func_800FC6B0(0xE);
                    }
                }
            }
            _chskeletonexplode_spawnAtActorPosition(actor, position);
            return 1;
        }
        case 0xF:
            actorMarker_mark_delete(actor->marker);
            return 1;
        case 0x3D:
            spawnPosition = D_80800F00_chtoxicroombits;
            actor_spawnWithYaw_f32(0x178, spawnPosition.v, 0)->actorDataf[7] = 8.0f;
            return 1;
        default:
            return 0;
    }
}

void chtoxicroombits_actor3EA_draw(Actor *actor, GraphicsBuffers *gfx) {
    f32 progress;
    f32 position[3];
    f32 scale[3];
    f32 squash;

    progress = ml_map_f(actor->position[2], 2000.0f, -2000.0f, 0.0f, 1.0f);
    actor->position[1] = func_800138D0(progress * 360.0f * 18.0f) * 3.0f + 395.0f;
    actor->rotation[0] = func_800138D0(progress * 360.0f * 18.0f);
    func_80101870(actor, gfx);
    if (actor->unk7C_12 && actor->marker->unk14 == 0x885) {
        camera_getCoords(scale);
        if (scale[0] < -400.0f) {
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 5, position);
        } else {
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, position);
        }
        if (position[2] < 650.0f && position[2] > 550.0f) {
            squash = mlAbsF(position[2] - 600.0f) / 50.0f;
        } else if (position[2] < -550.0f && position[2] > -650.0f) {
            squash = mlAbsF(position[2] + 600.0f) / 100.0f;
        } else {
            return;
        }
        ml_vec3f_assign_value(scale, 1.0f - squash, 1.0f - squash, 1.0f);
        draw_setRenderMode(1);
        draw_drawScaledImageAtPosition(gfx, asset_load(0x9DE), 0, 0, position, scale);
    }
}

ActorData* chtoxicroombits_actor3EA_getActorData()
{
    return &D_80800FB0_chtoxicroombits;
}
s32 chtoxicroombits_getGhostRowInterval(void) {
    return D_80800FF8_chtoxicroombits[6 - (chtoxicroombits_getStage() ? chtoxicroombits_getStage() : 6)].ghostRowInterval;
}

f32 chtoxicroombits_getSpeed(void) {
    return D_80800FF8_chtoxicroombits[6 - (chtoxicroombits_getStage() ? chtoxicroombits_getStage() : 6)].speed / 10.0f;
}

void chtoxicroombits_setStage(s32 arg0) {
    flag_setMultipleValue(FLAG2_6DF_UNK, arg0, 3);
}

s32 chtoxicroombits_getStage(void) {
    if ((collectable_isSpawned(0x38, 1) == 0) && (_glcutDll_isCutsceneActive(0x41) == 0)) {
        return flag_getMultipleValue(FLAG2_6DF_UNK, 3);
    }
    return 6;
}

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chtoxicroombits_init;

void chtoxicroombits_init(Actor *this) {
    s32 i;

    if (!flag_getValue(FLAG2_6E2_UNK)) {
        chtoxicroombits_setStage(6);
        flag_setValueTrue(FLAG2_6E2_UNK);
    }
    *(f32 *)((u8 *)this + 0x34) = chtoxicroombits_getSpeed();
    this->unk79_4 = chtoxicroombits_getGhostRowInterval();
    if (func_800DB9B0()) {
        ((Struct_chtoxicroombits_init *)this)->unk6C_0 = 0;
    } else {
        ((Struct_chtoxicroombits_init *)this)->unk6C_0 = 8;
    }
    *(f32 *)((u8 *)this + 0x58) = *(f32 *)((u8 *)this + 0x34) / 16;
    *(f32 *)((u8 *)this + 0x18) = 0.0f;
    for (i = 16; i != 0; i--) {
        if (--this->unk79_4 == 0) {
            chtoxicroombits_queueGhostRow(this, i);
        }
    }
}

void chtoxicroombits_update(Actor *actor) {
    Actor *baddies[20];
    f32 step;
    f32 position[3];
    s32 playerOnTrack;
    s32 i;
    s32 count;

    count = _subaddiefind_findActorsByPropId(0x3EA, baddies, 20);
    if (actor->actorDataf[7] + 0.05f < chtoxicroombits_getSpeed()) {
        actor->actorDataf[7] = actor->actorDataf[7] + 0.05f;
    } else if (chtoxicroombits_getSpeed() < actor->actorDataf[7] - 0.05f) {
        actor->actorDataf[7] = actor->actorDataf[7] - 0.05f;
    } else {
        actor->actorDataf[7] = chtoxicroombits_getSpeed();
    }
    _subaddieaudioloop_setPitch(actor, ml_map_f(chtoxicroombits_getStage(), 6.0f, 1.0f, 0.45f, 0.7f));
    camera_getCoords(position);
    if (position[0] > -200.0f && !flag_getValue(FLAG3_A04_UNK) && flag_getValue(FLAG_1BD_UNK)) {
        _subaddieaudioloop_setVolume(actor, 8000);
    } else {
        _subaddieaudioloop_setVolume(actor, 22000);
    }
    _subaddieaudioloop_update(actor, actor->position, 1, D_80801004_chtoxicroombits);
    if (timer_countUp(&actor->unk58) >= actor->actorDataf[7] / 16) {
        actor->unk58 -= actor->actorDataf[7] / 16;
        if (--actor->unk79_4 == 0) {
            chtoxicroombits_queueGhostRow(actor, 0);
        }
    }
    playerOnTrack = chtoxicroombits_addTrackVelocity(actor);
    step = time_getDelta() / (actor->actorDataf[7] / 16) * 250.0f;
    for (i = 0; i < count; i++) {
        baddies[i]->position[2] -= step;
        if (baddies[i]->position[2] < -2000.0f) {
            actor_mark_delete(baddies[i]);
        } else if (playerOnTrack) {
            _sudeflect_updateCylinderCollisions(baddies[i]->position, actor_getModelHeight(baddies[i]), 0, actor_getModelRadius(baddies[i]), 0x1E);
        }
    }
    if (actor->actorDataf[0] != 0.0f && timer_reachedZero_dupe(&actor->actorDataf[0])) {
        if (actor->unk64_19) {
            _capod_entrypoint_13(actor->marker, NULL, 5, 0x90);
            actor->actorDataf[1] = actorList_getFromMarker(collectable_getMarkerForJiggy(0x38, 1))->position[1];
        } else if (!flag_getValue(FLAG_1BE_UNK)) {
            flag_setValueTrue(FLAG_1BE_UNK);
            _capod_entrypoint_13(actor->marker, NULL, 3, 0x10);
        }
    }
}

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chtoxicroombits_960;

void chtoxicroombits_queueGhostRow(Actor *this, s32 arg1) {
    Struct_chtoxicroombits_960 *s = (Struct_chtoxicroombits_960 *)this;

    if (_glcutDll_isCutsceneActive(0x41)) {
        if ((1 << s->unk6C_0) & 0x410) {
            arg1 += 100;
        }
        s->unk6C_0++;
    } else if (--s->unk6C_0 == 0) {
        arg1 += 100;
        s->unk6C_0 = 8;
    }
    func_80108B04(this, arg1);
    this->unk79_4 = chtoxicroombits_getGhostRowInterval();
}

void chtoxicroombits_actor3EB_draw(Actor *actor, GraphicsBuffers *gfx) {
    Vec3f_chtoxicroombits position = D_80801010_chtoxicroombits;
    s32 i;

    position.v[2] += ml_map_f(actor->unk58, 0.0f, actor->actorDataf[7] / 16, 250.0f, 0.0f);
    for (i = 0; i < 16; i++) {
        f32 progress = ml_map_f(position.v[2], -2000.0f, 2000.0f, 0.0f, 1.0f);
        Vec3f_chtoxicroombits rotation = D_8080101C_chtoxicroombits;

        position.v[1] = func_800138D0(progress * 360.0f * 18.0f) * 3.0f + 395.0f;
        rotation.v[0] = func_800138D0(progress * 360.0f * 18.0f);
        func_800DF830(1);
        modelRender_drawModelToBuffer(gfx, position.v, rotation.v, 1.0f, NULL, (s32)asset_load(0x882));
        position.v[2] += 250.0f;
    }
}

s32 chtoxicroombits_addTrackVelocity(Actor *this) {
    f32 pos[3];

    character_getCoords(character_getActiveIndex(), pos);
    if (pos[0] >= -600.0f && pos[0] <= -200.0f) {
        if (character_isStable(character_getActiveIndex())) {
            ml_vec3f_assign_value(pos, 0.0f, 0.0f, -(4000.0f / this->actorDataf[7]));
            character_addVelocityToPosition(character_getActiveIndex(), pos);
        }
        return TRUE;
    }
    return FALSE;
}

s32 chtoxicroombits_eventHandler(Actor *actor, u32 event, s32 arg2) {
    switch (event) {
        case 0x34:
            if (arg2) {
                actor->unk64_19 = TRUE;
                actor->actorDataf[0] = 0.25f;
            } else {
            if (!flag_getValue(FLAG2_6AB_UNK)) {
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x133E, 7, actor->position, 0xA3);
                flag_setValueTrue(FLAG2_6AB_UNK);
            } else {
                meter_startAirDrain(4);
            }
            actor->unk64_19 = FALSE;
            actor->actorDataf[0] = 1.5f;
            }
            return 1;
        case 0xE:
            if (arg2 == 5) {
                f32 position[3];

                ml_vec3f_copy(position, actorList_getFromMarker(collectable_getMarkerForJiggy(0x38, 1))->position);
                if (actor->actorDataf[1] < position[1]) {
                    position[1] = actor->actorDataf[1];
                } else {
                    actor->actorDataf[1] = position[1];
                }
                _capod_entrypoint_19(position);
            }
            return 3;
        case 0x2E:
            if (*(s16 *)&arg2 == 0x133E) {
                meter_startAirDrain(4);
            }
            return 1;
        case 0x3D: {
            Actor *baddie = actor_spawnWithYaw_f32(0x3EA, D_80801028_chtoxicroombits, 0xB4);

            actor_addFlags(baddie, 0x40);
            if (arg2 >= 100) {
                func_80103140(baddie, 0x885, baddie->marker->unk16);
                arg2 -= 100;
            } else {
                func_80103140(baddie, 0x884, baddie->marker->unk16);
            }
            baddie->position[2] -= ml_map_f(arg2, 0.0f, 16.0f, 0.0f, 4000.0f);
            return 1;
        }
        default:
            return 0;
    }
}

ActorData* chtoxicroombits_actor3EB_getActorData()
{
    return &D_80801034_chtoxicroombits;
}
