#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    u8 pad24[4];
    f32 unk28[3];
    f32 unk34;
    u8 pad38[0x18];
    s32 unk50;
} Struct_chtrashcompactor_actor;

s32 activePlayer_canReadInput(void);
s32 activePlayer_getFloorProperties(void);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
f32 _subaddieaudioloop_updateRepeating(Actor *, f32 *, s32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void light_getDefaultColor(s32 *);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
s32 flag_getValue(s32);
s32 func_800F6438(u32);
s32 character_canReadInput(s32);
void character_getCoords(s32, f32[3]);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 event_sendToActorsOfType(s32, s32, s32);
void _chmrtannoy_playAlarmSound(void);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void flag_setValueTrue(s32);
void func_80101FDC(Actor *, u32);
s32 activePlayer_isStable(void);
void func_80090708(s32);
s32 timer_reachedZero(f32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 camShake_play(s32, f32, f32);
void rumble_play(s32, f32, f32, f32);
void activePlayer_checkInterrupt(s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void activePlayer_setControlsLocked(s32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_getModelBoundingBox(Actor *, f32 *, f32 *);
void ml_vec3f_add(f32[3], f32[3]);
void _sudeflect_updateBoxCollisions(f32 *, f32 *, s32);
Actor *actor_spawnChild(s32, Actor **);
void actor_copySpawnSettings(Actor *, Actor *);
void _capod_entrypoint_14(void);
void func_80108B04(Actor *, u32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setPreset(Actor*, u32);
void _subaddiefade_setColor(Actor*, s32*);

void chtrashcompactor_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtrashcompactor_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtrashcompactor_eventHandler(Actor *this, s32 event, s32 arg2);
void func_80102EC0(Actor *);
extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void chtrashcompactor_actor3B6_init(s32 arg0);
s32 chtrashcompactor_actor3B6_eventHandler(Actor *actor, s32 event, s32 arg2);
void _chdoor_update(Actor *);
void chtrashcompactor_actor3B7_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_808008D0_chtrashcompactor = {
    /*0x0*/ 0x319,
    /*0x2*/ 0x3B4,
    /*0x4*/ 0x746,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtrashcompactor_update,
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
    /*0x34*/ chtrashcompactor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x412,
    /*0x40*/ chtrashcompactor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800918_chtrashcompactor = {
    /*0x0*/ 0x31A,
    /*0x2*/ 0x3B5,
    /*0x4*/ 0x747,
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
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x812,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800960_chtrashcompactor = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3B6,
    /*0x4*/ 0x7B8,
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
    /*0x34*/ chtrashcompactor_actor3B6_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chtrashcompactor_actor3B6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808009A8_chtrashcompactor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x3B7,
    /*0x4*/ 0x7A3,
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
    /*0x24*/ 0x2,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtrashcompactor_actor3B7_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_808009F0_chtrashcompactor[3] = { 0.0f, 1000.0f, 0.0f };
s32 D_808009FC_chtrashcompactor[4] = { 0x001304CE, 0x000D00C0, 0x00D90018, 0x00020000 };
s32 D_80800A0C_chtrashcompactor[7] = { 0x001304DC, 0x000C0000, 0x00D9014C, 0x01190015, 0x000000D9, 0x00330002, 0x00000000 };

ActorData* chtrashcompactor_actor3B4_getActorData()
{
    return &D_808008D0_chtrashcompactor;
}

ActorData* chtrashcompactor_actor3B5_getActorData()
{
    return &D_80800918_chtrashcompactor;
}

ActorData* chtrashcompactor_actor3B6_getActorData()
{
    return &D_80800960_chtrashcompactor;
}

ActorData* chtrashcompactor_actor3B7_getActorData()
{
    return &D_808009A8_chtrashcompactor;
}

void chtrashcompactor_init(Actor *actor) {
    s32 color[3];

    ml_vec3f_copy(((Struct_chtrashcompactor_actor *)actor)->unk18, actor->position);
    ml_vec3f_copy(((Struct_chtrashcompactor_actor *)actor)->unk28, actor->position);
    ((Struct_chtrashcompactor_actor *)actor)->unk28[1] = 0.0f;
    if (actor->unk74_7 == 0x32) {
        ((Struct_chtrashcompactor_actor *)actor)->unk50 = 0x8000000;
    } else {
        ((Struct_chtrashcompactor_actor *)actor)->unk50 = 0x10000000;
    }
    ((Struct_chtrashcompactor_actor *)actor)->unk34 = 800.0f;
    light_getDefaultColor(color);
    _subaddiefade_setColor(actor, color);
}

void chtrashcompactor_update(Actor *actor) {
    s32 character;
    s32 disabled;
    s32 deflect;
    f32 coords[3];
    s32 crushDone;
    f32 crushProgress;
    s32 lidDone;
    s32 pad;
    s32 openDone;
    s32 riseDone;
    f32 riseProgress;
    Actor *child;
    f32 sp44[3];
    f32 sp38[3];

    character = character_getActiveIndex();
    disabled = character_includedInTransformMask(character, 0x10000);
    deflect = FALSE;
    if (!disabled && !flag_getValue(FLAG_1A0_UNK)) {
        if (func_800F6438(character) && character_canReadInput(character) && (actor->unk74_7 == 0x33)) {
            character_getCoords(character, coords);
            if ((coords[0] > -2500.0f) && (coords[2] > -800.0f)) {
                actor->unk64_19 = TRUE;
                _capod_entrypoint_13(actor->marker, NULL, 8, 0x10);
                event_sendToActorsOfType(0x3A7, 0xA, 1);
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x1334, 0x44, actor->position, 0xA3);
                flag_setValueTrue(FLAG_1A0_UNK);
                func_80101FDC(actor, 2);
                actor->unk58 = 8.0f;
            }
        }
        disabled = TRUE;
    }
    actor->unk54 = _subaddieaudioloop_updateRepeating(actor, D_808009F0_chtrashcompactor, actor->unk70_10 != 1, actor->unk54);
    switch (actor->unk70_10) {
        case 1:
            deflect = TRUE;
            if (!disabled && activePlayer_isStable() && (activePlayer_getFloorProperties() & *(s32 *)&actor->unk50) && activePlayer_canReadInput()) {
                func_80090708(2);
                actor->unk64_19 = TRUE;
                _capod_entrypoint_13(actor->marker, NULL, (actor->unk74_7 == 0x32) ? 2 : 4, 0x20);
                func_80101FDC(actor, 3);
                actor->unk58 = 0.45f;
            }
            break;
        case 2:
            if (timer_reachedZero(&actor->unk58)) {
                actor->unk64_20 = TRUE;
                func_80101FDC(actor, 3);
                actor->unk58 = 0.45f;
            }
            break;
        case 3:
            crushDone = timer_reachedZero(&actor->unk58);
            crushProgress = ml_mapEaseInOut_f(actor->unk58, 0.0f, 0.45f, 1.0f, 0.0f);
            ml_vec3f_interpolate(actor->position, ((Struct_chtrashcompactor_actor *)actor)->unk18, ((Struct_chtrashcompactor_actor *)actor)->unk28, crushProgress);
            if (crushDone) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808009FC_chtrashcompactor);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800A0C_chtrashcompactor);
                camShake_play(2, 80.0f, 0.85f);
                rumble_play(0, 2.0f, 1.0f, 1.0f);
                func_80101FDC(actor, 4);
                if (!actor->unk64_20) {
                    activePlayer_checkInterrupt(0x9A);
                }
                actor->unk58 = 0.85f;
            }
            break;
        case 4:
            lidDone = timer_reachedZero(&actor->unk58);
            ((Struct_chtrashcompactor_actor *)actor)->unk34 = ml_map_f(actor->unk58, 0.0f, 0.85f, 400.0f, 800.0f);
            if (lidDone) {
                func_80101FDC(actor, 5);
                actor->unk58 = 0.8f;
            }
            break;
        case 5:
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 6);
                actor->unk58 = 0.15f;
            }
            break;
        case 6:
            openDone = timer_reachedZero(&actor->unk58);
            ((Struct_chtrashcompactor_actor *)actor)->unk34 = ml_map_f(actor->unk58, 0.0f, 0.15f, 800.0f, 400.0f);
            if (openDone) {
                if (!actor->unk64_20) {
                    func_80090708(0);
                    activePlayer_checkInterrupt(0x5A);
                    activePlayer_setControlsLocked(1);
                }
                func_80101FDC(actor, 7);
                actor->unk58 = 1.0f;
            }
            break;
        case 7:
            riseDone = timer_reachedZero(&actor->unk58);
            riseProgress = ml_mapEaseInOut_f(actor->unk58, 0.0f, 0.45f, 0.0f, 1.0f);
            ml_vec3f_interpolate(actor->position, ((Struct_chtrashcompactor_actor *)actor)->unk18, ((Struct_chtrashcompactor_actor *)actor)->unk28, riseProgress);
            if (riseDone) {
                if (!actor->unk64_20) {
                    activePlayer_setControlsLocked(0);
                    if (actor->unk64_19) {
                        _capod_entrypoint_14();
                        actor->unk64_19 = FALSE;
                    }
                }
                actor->unk64_20 = FALSE;
                func_80101FDC(actor, 8);
                actor->unk58 = 3.5f;
            }
            break;
        case 8:
            deflect = TRUE;
            if (timer_reachedZero(&actor->unk58)) {
                func_80101FDC(actor, 1);
            }
            break;
    }
    if (actor->unk3C != NULL) {
        child = actorList_getFromMarker(actor->unk3C);
        ml_vec3f_copy(child->position, actor->position);
        child->position[1] += ((Struct_chtrashcompactor_actor *)actor)->unk34;
    }
    if (deflect) {
        actor_getModelBoundingBox(actor, sp44, sp38);
        ml_vec3f_add(sp44, actor->position);
        ml_vec3f_add(sp38, actor->position);
        _sudeflect_updateBoxCollisions(sp44, sp38, 0xA);
    }
}

s32 chtrashcompactor_eventHandler(Actor *this, s32 event, s32 arg2) {
    Actor *spawned;

    switch (event) {
        case 0x3D:
            spawned = actor_spawnChild(0x3B5, &this);
            if (spawned != NULL) {
                actor_copySpawnSettings(spawned, this);
                spawned->position[1] += this->actorDataf[7];
                this->unk3C = spawned->marker;
            }
            break;
        case 0x95:
            this->unk3C = NULL;
            func_80108B04(this, 0);
            if (!flag_getValue(FLAG_1A0_UNK)) {
                event_sendToActorsOfType(0x3A7, 0xA, 0);
                return 1;
            }
            break;
        case 0xB:
            if (arg2 == 8) {
                this->unk64_19 = FALSE;
            }
            return 3;
        case 0x9F:
            if (this->unk64_19) {
                _capod_entrypoint_14();
                this->unk64_19 = FALSE;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chtrashcompactor_actor3B6_init(s32 arg0) {
    _chswitch_initWithAnimation(arg0, FLAG3_9F5_UNK);
    _chswitch_setFlags(arg0, 0x200);
    _chswitch_entrypoint_9(arg0);
}

s32 chtrashcompactor_actor3B6_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 7) {
        return event_sendToActorsOfType(0x3B7, 7, 0);
    }
    return _chswitch_actor33F_eventHandler(actor, event, arg2);
}

void chtrashcompactor_actor3B7_init(s32 arg0) {
    u8 pad_stack[8];
    s32 sp24;

    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 200.0f, 1, 0x9F5) != 0) {
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
        _chdoormake_setPreset(arg0, 0xC);
    }
    light_getDefaultColor(&sp24);
    _subaddiefade_setColor(arg0, &sp24);
}
