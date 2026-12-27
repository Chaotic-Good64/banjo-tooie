#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    s32 unk18;
} Struct_chfactorycrusher_6CC;

Actor *actorList_getFromMarker(ActorMarker *);
void camShake_setFalloffRange(s32, f32, f32);
void *actor_getAdditionalMem(Actor *, u32);
s32 flag_getValue(s32);
s32 timer_reachedZero_dupe(f32 *);
s32 character_includedInTransformMask(s32, s32);
s32 character_getCurrentHealth(s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void character_setControlsLocked(u32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void actor_disableMarkerCollision(Actor *);
void func_80101FDC(Actor *, u32);
s32 timer_reachedZero(f32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
s32 func_800E1610(s32, f32, f32, f32 *);
void camera_getTargetPosition(f32 *);
f32 mlAbsF(f32);
void rumble_playEven(s32, f32, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
u32 actor_setMarkerCollision(Actor *, s32);
Actor *_subaddiefind_findNearestOtherActor(Actor *, u32, s32, s32);
void camera_getCoords(f32[3]);
s32 character_checkInterrupt(s32, u32);
void character_getCoords(s32, f32[3]);
void character_setPendingCoords(s32, f32*);
s32 actor_getModelBoundingBox(Actor *, f32 *, f32 *);
void actor_enableMarkerCollision(Actor *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
f32 ml_min_f(f32, f32);
f32 ml_max_f(f32, f32);
void character_pushOutOfBox(s32, f32 *, f32 *);
u32 character_getActiveIndex(void);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void _chmrtannoy_playAlarmSound(void);

void chfactorycrusher_pushPlayerOut(Actor *actor);
s32 chfactorycrusher_isPlayerInArea(Actor *this, f32 pos[3]);
s32 chfactorycrusher_interruptPlayer(Actor *actor);
Actor *chfactorycrusher_getLinkedActor(Actor *actor);
void chfactorycrusher_interpolatePosition(Actor *actor, f32 arg1);
void chfactorycrusher_limitPlayerPosition(Actor *actor);

void chfactorycrusher_update(Actor *actor);
void func_80105834(Actor *);
void chfactorycrusher_actor3BA_draw(Actor *actor, GraphicsBuffers *arg1);
void chfactorycrusher_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorycrusher_eventHandler(Actor *actor, s32 arg1, s32 arg2);
extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfactorycrusher_actor3BB_init(s32 arg0);
s32 chfactorycrusher_actor3BB_eventHandler(Actor *this, s32 event, s32 arg2);

ActorData D_80800A50_chfactorycrusher = {
    /*0x0*/ 0x31F,
    /*0x2*/ 0x3BA,
    /*0x4*/ 0x74A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorycrusher_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactorycrusher_actor3BA_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2000,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1C,
    /*0x32*/ 0,
    /*0x34*/ chfactorycrusher_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x402,
    /*0x40*/ chfactorycrusher_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800A98_chfactorycrusher = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3BB,
    /*0x4*/ 0x942,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorycrusher_actor3BB_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorycrusher_actor3BB_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800AE0_chfactorycrusher[6] = { 0x001304CE, 0x000D00C0, 0x00D90018, 0x000107D0, 0x1F400000, 0x00000000 };

ActorData* chfactorycrusher_actor3BA_getActorData()
{
    return &D_80800A50_chfactorycrusher;
}

ActorData* chfactorycrusher_actor3BB_getActorData()
{
    return &D_80800A98_chfactorycrusher;
}

void chfactorycrusher_init(Actor *this) {
    f32 *bounds;
    f32 a[3];
    f32 b[3];
    s32 i;

    ml_vec3f_copy(this->actorDataf, this->position);
    ml_vec3f_copy(&this->actorDataf[4], this->position);
    ml_translateAngleDist(&this->actorDataf[4], this->rotation[1], 500.0f);
    this->unk58 = 0.0f;
    actor_enableMarkerCollision(this);
    bounds = (f32 *)actor_getAdditionalMem(this, 0);
    if (actor_getModelBoundingBox(this, a, b)) {
        ml_vec3f_rotate_yaw(a, a, this->rotation[1]);
        ml_vec3f_rotate_yaw(b, b, this->rotation[1]);
        for (i = 0; i < 3; i++) {
            bounds[i] = ml_min_f(a[i], b[i]);
            bounds[i + 3] = ml_max_f(a[i], b[i]);
        }
    }
    if (this->unk74_7 != 0x32) {
        func_80101FDC(this, 6);
        func_80103110(this, 0);
    }
}

void chfactorycrusher_update(Actor *actor) {
    Struct_chfactorycrusher_6CC *mem = actor_getAdditionalMem(actor, 0);
    Actor *other = chfactorycrusher_getLinkedActor(actor);

    switch (actor->unk70_10) {
        case 1: {
            f32 coords[3];
            s32 event;

            if (!flag_getValue(FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff) && !actor->unk64_19 && mem->unk18 == 0 &&
                timer_reachedZero_dupe(&actor->unk58)) {
                actor->unk64_20 = FALSE;
                if (chfactorycrusher_isPlayerInArea(actor, coords)) {
                    if (character_includedInTransformMask(character_getActiveIndex(), 0x10000) ||
                        character_getCurrentHealth(character_getActiveIndex()) >= 2) {
                        event = (actor->actorDataf[0] < coords[0]) ? 0x22 : 0x1E;
                        _capod_entrypoint_13(actor->marker, NULL, event, 0);
                        actor->unk64_19 = TRUE;
                    }
                    character_setControlsLocked(character_getActiveIndex(), 1);
                    actor->unk64_20 = TRUE;
                    event_sendToActorsOfType(0x3EE, 0xB9, 0);
                    actor_disableMarkerCollision(actor);
                    actor_disableMarkerCollision(other);
                }
                func_80101FDC(actor, 2);
                actor->unk58 = 0.25f;
            }
            actor->actorDataf[7] = 0.0f;
            break;
        }
        case 2: {
            s32 done;
            f32 coords[3];
            f32 volume;

            done = timer_reachedZero(&actor->unk58);
            actor->actorDataf[7] = ml_mapEaseInOut_f(actor->unk58, 0.0f, 0.25f, 1.0f, 0.0f);
            chfactorycrusher_interpolatePosition(actor, actor->actorDataf[7]);
            chfactorycrusher_interpolatePosition(other, actor->actorDataf[7]);
            if (actor->unk64_20) {
                chfactorycrusher_limitPlayerPosition(actor);
            }
            if (done) {
                if (actor->unk74_7 == 0x32) {
                    camShake_setFalloffRange(func_800E1610(2, 80.0f, 0.85f, &actor->actorDataf[4]), 2000.0f, 8000.0f);
                    camera_getTargetPosition(coords);
                    volume = 800.0f / ml_max_f(800.0f, mlAbsF(coords[2] - 4000.0f)) * 2.75f;
                    if (volume > 0.25f) {
                        rumble_playEven(0, volume, 0.35f);
                    }
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800AE0_chfactorycrusher);
                }
                chfactorycrusher_interruptPlayer(actor);
                func_80101FDC(actor, 3);
                actor->unk58 = 0.35f;
            }
            break;
        }
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80101FDC(actor, 4);
                actor->unk58 = 1.5f;
            }
            actor->actorDataf[7] = 1.0f;
            break;
        case 4: {
            f32 unused[2];
            s32 done;

            done = timer_reachedZero(&actor->unk58);
            actor->actorDataf[7] = ml_mapEaseInOut_f(actor->unk58, 0.0f, 1.5f, 0.0f, 1.0f);
            chfactorycrusher_interpolatePosition(actor, actor->actorDataf[7]);
            chfactorycrusher_interpolatePosition(other, actor->actorDataf[7]);
            if (done) {
                func_80101FDC(actor, 1);
                if (actor->unk64_20) {
                    actor->unk58 = 2.0f;
                } else {
                    actor->unk58 = 0.0f;
                }
                actor->unk64_20 = FALSE;
            }
            break;
        }
        case 5:
            chfactorycrusher_interpolatePosition(actor, actor->actorDataf[7]);
            chfactorycrusher_interpolatePosition(other, actor->actorDataf[7]);
            break;
    }
    if (!actor->unk64_19) {
        chfactorycrusher_pushPlayerOut(actor);
        chfactorycrusher_pushPlayerOut(other);
        if (!actor->unk64_20) {
            actor_setMarkerCollision(actor, actor->unk7C_12);
            actor_setMarkerCollision(other, other->unk7C_12);
        }
    }
}

s32 chfactorycrusher_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfactorycrusher_6CC *mem = actor_getAdditionalMem(actor, 0);
    Actor *other;

    switch (arg1) {
        case 0x95:
            other = _subaddiefind_findNearestOtherActor(actor, 0x3BA, -1, 0);
            if (other != NULL) {
                actor->unk3C = other->marker;
            }
            mem->unk18 = 0;
            break;
        case 0xB:
            if (arg2 == 0x1E || arg2 == 0x22) {
                other = chfactorycrusher_getLinkedActor(actor);
                other->unk64_19 = actor->unk64_19 = FALSE;
                character_setControlsLocked(character_getActiveIndex(), 0);
                event_sendToActorsOfType(0x3EE, 0xBA, 0);
            }
            return 3;
        default:
            return 0;
    }
    return 1;
}

void chfactorycrusher_actor3BA_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 coords[3];

    camera_getCoords(coords);
    if (coords[2] > 2500.0f) {
        func_80101870(actor, arg1);
    }
}

void chfactorycrusher_pushPlayerOut(Actor *actor) {
    Struct_chfactorycrusher_6CC *mem = actor_getAdditionalMem(actor, 0);
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_sum(sp30, mem->unk0, actor->position);
    ml_vec3f_sum(sp24, mem->unkC, actor->position);
    character_pushOutOfBox(character_getActiveIndex(), sp30, sp24);
}

s32 chfactorycrusher_isPlayerInArea(Actor *this, f32 pos[3]) {
    if (!character_canReadInput(character_getActiveIndex())) {
        return 0;
    }
    character_getCoords(character_getActiveIndex(), pos);
    if (-2350.0f < pos[0] && pos[0] < 3550.0f && 3400.0f < pos[2] && pos[2] < 4600.0f) {
        return 1;
    }
    return 0;
}

s32 chfactorycrusher_interruptPlayer(Actor *actor) {
    Struct_chfactorycrusher_6CC *mem = actor_getAdditionalMem(actor, 0);
    s32 character;

    if (actor->unk64_20) {
        character = character_getActiveIndex();
        if (character_getCurrentHealth(character) == 1 && !character_includedInTransformMask(character, 0x10000)) {
            character_setControlsLocked(character, 0);
            mem->unk18 = 1;
        }
        character_checkInterrupt(character, 0x5C);
        return 1;
    }
    return 0;
}

Actor *chfactorycrusher_getLinkedActor(Actor *actor) {
    return actorList_getFromMarker(actor->unk3C);
}

void chfactorycrusher_interpolatePosition(Actor *actor, f32 arg1) {
    ml_vec3f_interpolate(actor->position, actor->actorDataf, &actor->actorDataf[4], arg1);
}

void chfactorycrusher_limitPlayerPosition(Actor *actor) {
    f32 otherZ;
    f32 actorZ;
    f32 coords[3];
    s32 character;
    Actor *other;

    character = character_getActiveIndex();
    other = chfactorycrusher_getLinkedActor(actor);
    actorZ = actor->position[2];
    otherZ = other->position[2];
    character_getCoords(character, coords);
    if (coords[2] < otherZ) {
        coords[2] = otherZ;
        character_setPendingCoords(character, coords);
    } else if (actorZ < coords[2]) {
        coords[2] = actorZ;
        character_setPendingCoords(character, coords);
    }
}

void chfactorycrusher_actor3BB_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff);
    _chswitch_setFlags(arg0, 1);
    _chswitch_entrypoint_9(arg0);
}

s32 chfactorycrusher_actor3BB_eventHandler(Actor *this, s32 event, s32 arg2) {
    if (event == 7) {
        _chmrtannoy_playAlarmSound();
        _subaddiedialog_show(this->marker, 0x1340, 4, this->position, 0xA3);
        return 1;
    }
    return _chswitch_actor33F_eventHandler(this, event, arg2);
}
