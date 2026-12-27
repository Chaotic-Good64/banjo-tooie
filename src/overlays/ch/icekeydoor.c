#include "common.h"
#include "gameflags.h"

s32 actor_isWithinActiveRegion(Actor *);
void activePlayer_resetDrone(void);
void func_8008F8D8(s32);
void activePlayer_setDroneCallback(void (*)(Actor *), ActorMarker *);
void func_8008F938(s32);
void activePlayer_droneToPositionAtSpeed(f32 *, f32);
void func_8010D5DC(Actor *);
void func_80101FDC(Actor *, u32);
void inventory_showValue(s32);
s32 timer_reachedZero_dupe(f32 *);
void func_80108B04(Actor *, u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void soundEffect_play(s32);
void inventory_decrementValue(s32);
Actor *actorList_getFromMarker(ActorMarker *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
u32 character_getActiveIndex(void);
void character_setControlState(s32, s32);
void flag_setValueTrue(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
void character_getCoords(s32, f32[3]);
void ml_translateAngleDist(f32 *, f32, f32);
void character_setControlStateWithPosition(s32, s32, f32 *);
s32 flag_getValue(s32);
s32 inventory_getValue(s32);
Prop *_nodeprop_findByActorIdAndActorPosition(s32, Actor *);
void _nodeprop_getPosition(Prop *, f32 *);
s32 _gspropctrl_entrypoint_12(Prop *);
s32 _glsplinefind_getIndexAtPosition(f32 *);
void func_80103110(Actor *, u32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void *spline_get(s32);
void spline_getPointAtProgress(void *, f32, f32[3]);
s32 actor_disableCollision(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void _subaddieskeleton_getReferencePosition(Actor *, s32, f32 *);
f32 ml_normalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
f32 func_80013970(f32);

s32 chicekeydoor_updateKey(Actor *actor, Actor *key);

void chicekeydoor_update(Actor *actor);
void func_80105834();
void chicekeydoor_draw(Actor *actor, GraphicsBuffers *arg1);
void func_80108ED0();
void func_80107C2C();
s32 chicekeydoor_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80800920_chicekeydoor[4] = { 0x001304AD, 0x000A0100, 0x00166D60, 0x00000000 };

ActorData D_80800930_chicekeydoor = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x512,
    /*0x4*/ 0x965,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ chicekeydoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chicekeydoor_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x841,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chicekeydoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800978_chicekeydoor[19] = {
    0x001D09E0, 0x001BFCE0, 0xFDA8002D, 0x00C8015E, 0x000E0000, 0x00500016, 0x10020027, 0x0000012C,
    0x000001F4, 0x0022004C, 0x004C0059, 0x00800015, 0x000000CC, 0x002B0180, 0x03000004, 0x00990007,
    0x00040031, 0xFFB5FFCE, 0x00000000,
};

void chicekeydoor_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 2:
            if (actor_isWithinActiveRegion(actor)) {
                activePlayer_resetDrone();
                func_8008F8D8(1);
                activePlayer_setDroneCallback(func_8010D5DC, actor->marker);
                func_8008F938(1);
                activePlayer_droneToPositionAtSpeed(actor->actorDataf, 500.0f);
                func_80101FDC(actor, 3);
            }
            break;
        case 3:
            inventory_showValue(0x53);
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80108B04(actor, 0);
                actor->unk58 = 5.0f;
                _capod_entrypoint_13(actor->marker, actor->marker, 0x1F, 0x10);
                soundEffect_play(0xE);
                inventory_decrementValue(0x53);
                func_80101FDC(actor, 5);
            }
            inventory_showValue(0x53);
            break;
        case 5:
            if (actor->unk3C != NULL) {
                Actor *key = actorList_getFromMarker(actor->unk3C);

                if (chicekeydoor_updateKey(actor, key)) {
                    sfxsource_playPackedAtPosition(0x7FFB5D6D, actor->position, 0x4B000FA);
                    actor->unk58 = 1.0f;
                    func_80101FDC(actor, 6);
                }
            }
            inventory_showValue(0x53);
            break;
        case 6:
            if (actor->unk3C != NULL) {
                Actor *key = actorList_getFromMarker(actor->unk3C);

                if (timer_reachedZero_dupe(&actor->unk58)) {
                    ml_getdiff_vec3f(&key->actorDataf[4], key->position, actor->position);
                    actor->unk58 = 4.0f;
                    key->rotation[0] = 90.0f;
                    sfxsource_playPackedAtPosition(0x7FFB5C56, actor->position, 0x4B000FA);
                    func_80101FDC(actor, 7);
                } else {
                    key->rotation[0] = ml_mapEaseInOut_f(actor->unk58, 1.0f, 0.0f, 0.0f, 90.0f);
                }
            }
            inventory_showValue(0x53);
            break;
        case 7:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                actor->rotation[1] = -90.0f;
                character_setControlState(character_getActiveIndex(), 0);
                flag_setValueTrue(FLAG_3E2_UNK);
                _subaddieaudioloop_freeActorSource(actor);
                sfxsource_playPackedAtPosition(0x7FFB5CC7, actor->position, 0x4B000FA);
                _subaddieDll_entrypoint_4(actor, 0);
                func_80101FDC(actor, 8);
            } else {
                f32 progress = ml_mapEaseInOut_f(actor->unk58, 4.0f, 0.0f, 0.0f, 1.0f);

                _subaddieaudioloop_update(actor, actor->position, 1, D_80800920_chicekeydoor);
                actor->rotation[1] = progress * -90.0f;
            }
            inventory_showValue(0x53);
            break;
        case 1:
        case 8:
            break;
    }
}

s32 chicekeydoor_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x32: {
            f32 position[3];

            character_getCoords(character_getActiveIndex(), position);
            ml_translateAngleDist(position, actor->actorDataf[3], 200.0f);
            character_setControlStateWithPosition(character_getActiveIndex(), 2, position);
            func_80101FDC(actor, 4);
            actor->unk58 = 1.0f;
            _subaddieDll_entrypoint_4(actor, 1);
            break;
        }
        case 0x95:
            if (flag_getValue(FLAG_3E2_UNK)) {
                actor->rotation[1] = -90.0f;
                func_80108B04(actor, 1);
                func_80101FDC(actor, 8);
            } else if (inventory_getValue(0x53)) {
                Prop *prop;
                f32 position[3];

                prop = _nodeprop_findByActorIdAndActorPosition(0x299, actor);
                _nodeprop_getPosition(prop, actor->actorDataf);
                actor->actorDataf[3] = _gspropctrl_entrypoint_12(prop);
                _nodeprop_getPosition(_nodeprop_findByActorIdAndActorPosition(0x511, actor), position);
                actor->actorDataf[7] = _glsplinefind_getIndexAtPosition(position);
                func_80101FDC(actor, 2);
            } else {
                func_80103110(actor, 0);
                func_80101FDC(actor, 1);
            }
            break;
        case 0x3D: {
            Actor *key;

            key = func_80108528(0x513, actor->position, 0, &actor);
            key->unk3C = actor->marker;
            actor->unk3C = key->marker;
            switch (arg2) {
                case 0:
                    spline_getPointAtProgress(spline_get(actor->actorDataf[7]), 0.0f, key->position);
                    key->scale = 0.1f;
                    break;
                case 1:
                    key->scale = 1.0f;
                    break;
            }
            actor_disableCollision(key);
            key->unk64_16 = FALSE;
            return 1;
        }
    }
    return 0;
}

void chicekeydoor_draw(Actor *actor, GraphicsBuffers *arg1) {
    Actor *key;

    func_80101870(actor, arg1);
    if (actor->unk3C != NULL && actor->unk7C_12) {
        key = actorList_getFromMarker(actor->unk3C);
        key->unk64_16 = TRUE;
        if ((s32)actor->unk70_10 >= 6) {
            _subaddieskeleton_getReferencePosition(actor, 4, key->position);
            key->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] - 180.0f);
        }
        func_80101870(key, arg1);
        key->unk64_16 = FALSE;
    }
}

ActorData* chicekeydoor_getActorData()
{
    return &D_80800930_chicekeydoor;
}

s32 chicekeydoor_updateKey(Actor *actor, Actor *key) {
    f32 progress;
    f32 yaw;
    s32 isDone;

    yaw = key->rotation[1];
    isDone = timer_reachedZero_dupe(&actor->unk58);
    progress = ml_map_f(actor->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
    spline_getPointAtProgress(spline_get(actor->actorDataf[7]), progress, key->position);
    key->rotation[0] = 0.0f;
    if (progress < 0.9f) {
        particleEmitter_spawnFromCommands(key->position, key->position, 1.0f, 1, D_80800978_chicekeydoor);
        key->rotation[1] = ml_normalizeAngle_f(ml_mapEaseInOut_f(progress, 0.0f, 0.9f, 0, 1260.0f));
    } else {
        key->rotation[1] = 180.0f;
    }
    if (progress < 0.5f) {
        key->scale = ml_mapEaseInOut_f(progress, 0.0f, 0.5f, 0.1f, 1.0f);
    } else {
        key->scale = 1.0f;
    }
    if ((yaw < 160.0f && key->rotation[1] >= 160.0f) || (yaw < 340.0f && key->rotation[1] >= 340.0f)) {
        sfxsource_playPackedAtPosition((((u32)(func_80013970(progress * 180.0f) * 0.4f + 1.2f * 1023.0f) & 0x7FF) << 21) + 0x1B5E64, key->position, 0x4B000FA);
    }
    return isDone;
}
