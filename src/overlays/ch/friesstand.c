#include "ch/friesstand.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfriesstand_Anim;

void chfriesstand_actor32D_update(Actor *this);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chfriesstand_actor32D_free(Actor* arg0);
void chfriesstand_actor32D_init(u8 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfriesstand_actor32D_eventHandler(Actor *this, s32 arg1, s32 arg2);
void func_80102EC0(Actor *);
void chfriesstand_actor32E_init(s32 arg0);
void _chdoor_update(Actor *);
void chfriesstand_actor331_init(Actor *actor);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void chfriesstand_actor332_init(s32 arg0);
s32 chfriesstand_actor332_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800E50_chfriesstand[10] = {
    0x00000001, 0x10AD0100, 0x00000001, 0xFFFF0200, 0x00000200, 0x11080100, 0x00000200, 0xFFFE0200,
    0xFFFEDFFF, 0x12100300,
};

Struct_chfriesstand_Anim D_80800E78_chfriesstand[7] = {
    { 0.0f, 0, 0 },
    { 10.0f, 0xD0, 1 },
    { 10.0f, 0xD1, 2 },
    { 10.0f, 0xD0, 1 },
    { 2.25f, 0xDA, 2 },
    { 10.0f, 0xD0, 2 },
    { 10.0f, 0xD1, 2 },
};

Struct_chfriesstand_Anim D_80800EB0_chfriesstand[3] = {
    { 0.0f, 0, 0 },
    { 2.25f, 0xDB, 68 },
    { 2.25f, 0xDB, 2 },
};

ActorData D_80800EC8_chfriesstand = {
    /*0x0*/ 0x1B9,
    /*0x2*/ 0x32D,
    /*0x4*/ 0x6AD,
    /*0x6*/ 1,
    /*0x8*/ D_80800E78_chfriesstand,
    /*0xC*/ chfriesstand_actor32D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x160,
    /*0x28*/ chfriesstand_actor32D_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfriesstand_actor32D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6412,
    /*0x40*/ chfriesstand_actor32D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800F10_chfriesstand = {
    /*0x0*/ 0x1BA,
    /*0x2*/ 0x32E,
    /*0x4*/ 0x6B0,
    /*0x6*/ 1,
    /*0x8*/ D_80800EB0_chfriesstand,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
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
    /*0x34*/ chfriesstand_actor32E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x2812,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800F58_chfriesstand = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x331,
    /*0x4*/ 0x775,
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
    /*0x24*/ 0x4000,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfriesstand_actor331_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800FA0_chfriesstand = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x332,
    /*0x4*/ 0x93D,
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
    /*0x24*/ 0,
    /*0x26*/ 0x808,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfriesstand_actor332_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfriesstand_actor332_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800FE8_chfriesstand[2] = { 0x001303FF, 0x00000000 };
f32 D_80800FF0_chfriesstand[4] = { 235.0f, 150.0f, 100.0f, 100.0f };
u32 D_80801000_chfriesstand[3] = { 0x00130419, 0x000D01A6, 0x01C00000 };
u32 D_8080100C_chfriesstand[4] = { 0x3E6B851F, 0x3E9EB852, 0x3EB33333, 0xBF800000 };
s32 D_8080101C_chfriesstand[4] = { 0x00130449, 0x000D0166, 0x01800016, 0x27100000 };
s32 D_8080102C_chfriesstand[3] = { 0x00130500, 0x000D0140, 0x01590000 };
s32 D_80801038_chfriesstand[3] = { 0x00130502, 0x000D0126, 0x01400000 };
s32 D_80801044_chfriesstand[3] = { 0x00130503, 0x000D0126, 0x01400000 };
s32 D_80801050_chfriesstand[3] = { 0x00130501, 0x000D0126, 0x01400000 };
f32 D_8080105C_chfriesstand[4] = { 0.81f, 0.84f, 0.865f, -1.0f };
s32 D_8080106C_chfriesstand[7] = { 0x001D095C, 0x00220002, 0x00050007, 0x000C0015, 0x00000099, 0x002B0080, 0x00CC0000 };
s32 D_80801088_chfriesstand[5] = { 0x009E0000, 0x012C0051, 0x00000006, 0x07320300, 0x00000000 };

ActorData* chfriesstand_actor32D_getActorData()
{
    return &D_80800EC8_chfriesstand;
}
ActorData* chfriesstand_actor32E_getActorData()
{
    return &D_80800F10_chfriesstand;
}
ActorData* chfriesstand_actor331_getActorData()
{
    return &D_80800F58_chfriesstand;
}
ActorData* chfriesstand_actor332_getActorData()
{
    return &D_80800FA0_chfriesstand;
}
s32 _glcutDll_isSpecialCutsceneActive();
s32 _subaddiefind_findActorByPropId(s32, s32);
s32 func_80102424(void *, s32);
s32 func_80103110(void *, s32);
s32 ml_vec3f_copy(void *, s32);

void chfriesstand_actor32D_init(u8 *arg0)
{
  s32 temp_v0;
  if (_glcutDll_isSpecialCutsceneActive() != 0)
  {
    func_80102424(arg0, 5);
  }
  else
  {
    *((u8 *) (((s8 *) arg0) + 0x65)) = (u8) (((*((u8 *) (((s8 *) arg0) + 0x65))) & 0xFFFE) | ((flag_getValue(FLAG_0A0_UNK) & 0xFF) & 1));
  }
  func_80103110(arg0, (*((u16 *) (((s8 *) arg0) + 0x64))) & 1);
  temp_v0 = _subaddiefind_findActorByPropId(0x331, 0);
  if (temp_v0 != 0)
  {
    ml_vec3f_copy(arg0 + 0x18, temp_v0 + 4);
    *((f32 *) (((s8 *) arg0) + 0x1C)) = (f32) (*((f32 *) (((s8 *) arg0) + 8)));
  }
}

s32 actor_getAnimIndex(Actor *);
s32 actor_isAnimTimerInRange(Actor *, f32, f32);
u32 character_getActiveIndex(void);
void character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
void _suexpression_update(void *, ActorMarker *, u32);
void _suexpression_setPlayerGazeSuppression(void *, s32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 actor_isAnimStopped(Actor *);
s32 inventory_getValue(s32);
void inventory_addValue(s32, s32);
void soundEffect_play(s32);
void actorMarker_mark_delete(ActorMarker *);
s32 actor_isAnimAt(Actor *, f32);
s32 character_includedInTransformMask(s32, s32);
void chfriesstand_playCookingSounds(Actor *);
void chfriesstand_playServingSounds(Actor *);
void chfriesstand_spawnFoodParticles(Actor *);
void chfriesstand_checkDialogue(Actor *);

void chfriesstand_actor32D_update(Actor *this) {
    if (actor_getAdditionalMem(this, 1) != NULL) {
        _suexpression_update(actor_getAdditionalMem(this, 1), this->marker, 0);
        if (actor_getAnimIndex(this) != 0xD0 || !actor_isAnimTimerInRange(this, 0.45f, 0.85f)) {
            _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(this, 1), 1);
        }
    }
    character_pushOutOfCylinder(character_getActiveIndex(), this->actorDataf, 300.0f, -10.0f, 200.0f);
    switch (this->unk70_10) {
    case 1:
        chfriesstand_playCookingSounds(this);
        if (actor_isAnimAt(this, 0.999f)) {
            if (this->unk6C_0 < 2) {
                this->unk6C_0++;
            } else {
                func_80102424(this, 2);
            }
        }
        chfriesstand_checkDialogue(this);
        break;
    case 2:
        chfriesstand_playServingSounds(this);
        chfriesstand_spawnFoodParticles(this);
        if (actor_isAnimStopped(this)) {
            this->unk6C_0 = 0;
            func_80102424(this, 1);
        }
        chfriesstand_checkDialogue(this);
        break;
    case 3:
        chfriesstand_playCookingSounds(this);
        break;
    case 4:
        _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800FE8_chfriesstand, 0.7f);
        if (actor_isAnimAt(this, 0.837f)) {
            if (this->unk3C != NULL) {
                soundEffect_play(0xE);
                inventory_addValue(0x4C, 5 - inventory_getValue(0x4C));
                actorMarker_mark_delete(this->unk3C);
                this->unk3C = NULL;
            }
            _subaddiedialog_show(this->marker, character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x110B : 0x10FD, 6, this->position, 0x51);
        }
        if (actor_isAnimStopped(this)) {
            this->unk6C_0 = 0;
            func_80102424(this, 1);
        }
        break;
    case 5:
        chfriesstand_playCookingSounds(this);
        if (actor_isAnimStopped(this)) {
            func_80102424(this, 6);
        }
        break;
    case 6:
        chfriesstand_playServingSounds(this);
        chfriesstand_spawnFoodParticles(this);
        if (actor_isAnimStopped(this)) {
            func_80102424(this, 5);
        }
        break;
    }
}

void chfriesstand_actor32D_free(Actor* arg0)
{
    chfriesstand_stopExpression(arg0);
}

s32 inventory_getValue(s32);
void actor_setAnimTimer(Actor *, f32);
void func_80108B04(Actor *, u32);
void activePlayer_setControlStateAtPosition(s32, f32 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _gcdialogcamera_setScaledView(f32 *, f32);
Actor *actorList_getFromMarker(ActorMarker *);
void chfriesstand_handleDialogueEvent(Actor *, s32, s32);
void chfriesstand_movePlayerToStand(Actor *, s32, s32);
void chfriesstand_spawnLinkedActor(Actor *);
void chfriesstand_startExpression(Actor *);

s32 chfriesstand_actor32D_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    s32 result;

    switch (arg1) {
    default:
        return 0;
    case 0x2E:
        chfriesstand_handleDialogueEvent(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x2F:
        chfriesstand_movePlayerToStand(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        activePlayer_setControlStateAtPosition(2, this->position);
        break;
    case 0x3D:
        chfriesstand_spawnLinkedActor(this);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_80800FF0_chfriesstand, this->scale);
        break;
    case 0xA:
        this->unk64_16 = TRUE;
        func_80102424(this, 3);
        actor_setAnimTimer(this, 0.0f);
        func_80103110(this, 1);
        if (this->unk3C != NULL) {
            actorList_getFromMarker(this->unk3C)->unk64_16 = this->unk64_16;
        }
        _capod_entrypoint_13(this->marker, NULL, 0x16, 0x30);
        _subaddiedialog_show(this->marker, 0x10E0, 4, this->position, 0x51);
        break;
    case 0x29:
        chfriesstand_startExpression(this);
        break;
    case 0x2A:
        chfriesstand_stopExpression(this);
        break;
    case 0x95:
        if (inventory_getValue(0x4C) == 0) {
            func_80108B04(this, 0);
        }
        break;
    case 0xB8:
        switch (arg2 & 0xFFFF) {
        default:
            return 0;
        case 1:
            result = this->unk3C ? 0x10AE : 0x10AF;
            return result;
        case 2:
            result = this->unk3C ? 0x1109 : 0x110A;
            return result;
        }
    }
    return 1;
}

void chfriesstand_playCookingSounds(Actor *arg0) {
    _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, D_80801000_chfriesstand, D_8080100C_chfriesstand);
}

s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
void chfriesstand_playServingSounds(Actor *actor) {
    f32 *position = actor->position;
    _subaddieaudioquick_playAtAnimTime(actor, position, &D_8080102C_chfriesstand, 0.08f);
    _subaddieaudioquick_playAtAnimTime(actor, position, &D_80801038_chfriesstand, 0.23f);
    _subaddieaudioquick_playAtAnimTime(actor, position, &D_80801044_chfriesstand, 0.34f);
    _subaddieaudioquick_playAtAnimTime(actor, position, &D_80801050_chfriesstand, 0.42f);
    _subaddieaudioquick_playAtAnimTimes(actor, position, &D_8080101C_chfriesstand, &D_8080105C_chfriesstand);
}

s32 actor_isAnimAt(Actor *, f32);
s32 _subaddieskeleton_getReferenceOrActorPosition(ActorMarker *, s32, f32[3]);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_setVerticalAccelRange(s32, s16, s16);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);

void chfriesstand_spawnFoodParticles(Actor *this) {
    f32 position[3];
    s32 emitter;

    if (actor_isAnimAt(this, 0.345f)) {
        if (!_subaddieskeleton_getReferenceOrActorPosition(this->marker, 4, position)) {
            return;
        }
        ml_translateAngleDist(position, this->rotation[1], 20.0f);
        emitter = func_800B53A4(0xC); func_800BABB8(emitter, position, NULL, this->scale, D_8080106C_chfriesstand);
        particleEmitter_setVerticalAccelRange(emitter, -100, -100);
        particleEmitter_setSphericalVelocityRange(emitter, 0xF, this->rotation[1] - 50.0f, this->scale * 300.0f, 0x14, this->rotation[1] + 50.0f, this->scale * 450.0f);
        particleEmitter_emitN(emitter, 0xC);
    }
    if (actor_isAnimAt(this, 0.43f)) {
        if (_subaddieskeleton_getReferenceOrActorPosition(this->marker, 4, position)) {
            emitter = func_800B53A4(5); func_800BABB8(emitter, position, NULL, this->scale * 1.2f, D_8080106C_chfriesstand);
            particleEmitter_setVerticalAccelRange(emitter, -800, -1000);
            particleEmitter_setSphericalVelocityRange(emitter, -0x19, this->rotation[1] + 90.0f - 10.0f, this->scale * 200.0f, -0xF, this->rotation[1] + 90.0f + 10.0f, this->scale * 400.0f);
            particleEmitter_emitN(emitter, 5);
        }
    }
}

void chfriesstand_startExpression(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1U) == NULL) {
        _suexpression_initActorData(arg0, 1, 0x51);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0x42480000, 0x41A00000);
        _suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x3E8);
    }
}

void chfriesstand_stopExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void chfriesstand_checkDialogue(Actor *this) {
    if (_subaddiedialog_tryStartDialogSet(this, this->position, (s32)D_80801088_chfriesstand, (s32)D_80800E50_chfriesstand, 5)) {
        activePlayer_setControlStateAtPosition(1, this->position);
    }
}

void _capod_entrypoint_14(void);
void activePlayer_setStateAndControl(s32);
void func_80090708(s32);
s32 _subaddiedialog_findDialogOption(Actor *, s32, s32, s32);

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chfriesstand_9F0;

void chfriesstand_handleDialogueEvent(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x10E0:
            _capod_entrypoint_14();
            ((Struct_chfriesstand_9F0 *)this)->unk6C_0 = 0;
            func_80102424(this, 1);
            break;
        case 0x10FD:
        case 0x110B:
            activePlayer_setStateAndControl(0);
            func_80102424(this, 1);
            break;
        default:
            if ((*(ActorMarker **)((u8 *)this + 0x3C) != NULL) && (_subaddiedialog_findDialogOption(this, arg1, (s32)D_80800E50_chfriesstand, 5) == 2)) {
                func_80102424(this, 4);
                func_80102424(actorList_getFromMarker(*(ActorMarker **)((u8 *)this + 0x3C)), 2);
            } else {
                ((Struct_chfriesstand_9F0 *)this)->unk6C_0 = 0;
                func_80102424(this, 1);
                func_80090708(0);
            }
            break;
    }
}

void activePlayer_resetDrone(void);
void activePlayer_setDroneCallback(void (*)(void), ActorMarker *);
void activePlayer_droneToPositionAtSpeed(f32 *, f32);
void player_getCachedCoords(f32 *);
void func_8010D5DC(void);
void ml_translateAngleDist(f32 *, f32, f32);
f32 ml_vec3f_distance(f32 *, f32 *);

void chfriesstand_movePlayerToStand(Actor *this, s32 arg1, s32 arg2) {
    f32 target[3];
    f32 position[3];
    f32 distance;

    if (this->unk3C != NULL && _subaddiedialog_findDialogOption(this, arg1, (s32)D_80800E50_chfriesstand, 5) == 2) {
        player_getCachedCoords(position);
        ml_vec3f_copy(target, (s32)this->position);
        ml_translateAngleDist(target, this->rotation[1], 255.0f);
        distance = ml_vec3f_distance(position, target);
        if (distance > 50.0f) {
            func_80090708(0);
            activePlayer_resetDrone();
            activePlayer_setDroneCallback(func_8010D5DC, this->marker);
            activePlayer_droneToPositionAtSpeed(target, 170.0f);
        }
    }
}

void _subaddiefade_setColor(Actor*, s32*);
void _subaddiefade_getColor(Actor*, s32*);
void actor_setScale(Actor*, f32);
Actor* actor_spawnChild(s32, Actor**);

void chfriesstand_spawnLinkedActor(Actor *arg0) {
    Actor *temp_v0 = actor_spawnChild(0x32E, &arg0);
    s32 sp20[3];

    actor_setScale(temp_v0, arg0->scale);
    _subaddiefade_getColor(arg0, sp20);
    _subaddiefade_setColor(temp_v0, sp20);
    arg0->unk3C = temp_v0->marker;
    temp_v0->unk64_16 = arg0->unk64_16;
}

void chfriesstand_actor32E_init(s32 arg0) 
{
}
s32 map_getCurrent(void);
s32 actor_disableMarkerCollision(Actor *);
void func_80101FDC();
s32 _glcutDll_isSpecialCutsceneActive(void);
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);

void func_80101FDC();
void chfriesstand_actor331_init(Actor *actor) {
    s32 state;
    if (map_getCurrent() == 0x124) {
        actor_disableMarkerCollision(actor);
    }
    actor->position[1] -= 225.0f;
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        state = -1;
        func_80101FDC(actor, 4);
    } else {
        state = 0xA0;
    }
    if (_chdoormake_openToOffset(actor, 0, 90.0f, 225.0f, 0x20, state)) {
        _chdoormake_setMotionSpeed(actor, 2.0f);
        _chdoormake_setPreset(actor, 3);
    }
}

void chfriesstand_actor332_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_0A0_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);

s32 chfriesstand_actor332_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 7) {
        event_sendToActorsOfType(0x331, 7, 0);
        event_sendToActorsOfType(0x32D, 0xA, 0);
    } else {
        return _chswitch_actor33F_eventHandler(actor, event, arg2);
    }
    return 1;
}
