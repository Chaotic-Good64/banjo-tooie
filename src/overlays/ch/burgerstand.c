#include "ch/burgerstand.h"

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chburgerstand_Anim;

extern u8 D_8011A270[];

s32 map_getCurrent(void);
void actor_disableMarkerCollision(Actor *);
void func_80101FDC(Actor *, u32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void func_8010D5DC(s32, s32);
void activePlayer_resetDrone(void);
void activePlayer_setDroneCallback(void *, ActorMarker *);
void activePlayer_droneToPositionAtSpeed(f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void func_80102EC0(Actor *);
void _chdoor_update(Actor *);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void _chswitch_update(Actor *);
s32 _glcutDll_isSpecialCutsceneActive();
s32 _subaddiefind_findActorByPropId(s32, s32);
s32 func_80102424(void *, s32);
s32 func_80103110(void *, s32);
s32 actor_getAnimIndex(Actor *);
s32 actor_isAnimTimerInRange(Actor *, f32, f32);
u32 character_getActiveIndex(void);
s32 character_pushOutOfCylinder(u32, f32 *, f32, f32, f32);
void _suexpression_update(void *, ActorMarker *, u32);
void _suexpression_setPlayerGazeSuppression(void *, s32);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 actor_isAnimStopped(Actor *);
s32 inventory_getValue(s32);
void inventory_addValue(s32, s32);
void soundEffect_play(s32);
void actorMarker_mark_delete(ActorMarker *);
void actor_setAnimTimer(Actor *, f32);
void func_80108B04(Actor *, u32);
void activePlayer_setControlStateAtPosition(s32, f32 *);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _gcdialogcamera_setScaledView(f32 *, f32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 _subaddieaudioquick_playAtAnimTimes(Actor *, f32 *, u32 *, u32 *);
s32 actor_findReachedAnimTime(Actor *, f32 *);
s32 _subaddieskeleton_getReferenceOrActorPosition(ActorMarker *, s32, f32[3]);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_setSphericalVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
void _subaddiefade_getColor(Actor *, s32 *);
void _subaddiefade_setColor(Actor *, s32 *);
void actor_setScale(Actor *, f32);
Actor *actor_spawnChild(s32, Actor **);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);

void chburgerstand_actor32B_init(u8 *arg0);
void chburgerstand_actor32B_update(Actor *this);
void chburgerstand_actor32B_free(Actor* arg0);
s32 chburgerstand_actor32B_eventHandler(Actor *this, s32 arg1, s32 arg2);
void chburgerstand_playAnimationSounds(Actor *this);
void chburgerstand_spawnFoodParticles(Actor *this);
void chburgerstand_startExpression(Actor *arg0);
void chburgerstand_stopExpression(Actor* arg0);
void chburgerstand_checkDialogue(Actor *this);
void chburgerstand_handleDialogueEvent(Actor *this, s32 arg1, s32 arg2);
void chburgerstand_movePlayerToStand(Actor *actor, s32 arg1, s32 arg2);
void chburgerstand_spawnLinkedActor(Actor *this);
void chburgerstand_actor32C_init(s32 arg0);
void chburgerstand_actor32F_init(Actor *this);
void chburgerstand_actor330_init(s32 arg0);
s32 chburgerstand_actor330_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800BC0_chburgerstand[10] = {
    0x00000001, 0x10AA0100, 0x00000001, 0xFFFF0200, 0x00000200, 0x11050100, 0x00000200, 0xFFFE0200,
    0xFFFEDFFF, 0x12100300,
};

Struct_chburgerstand_Anim D_80800BE8_chburgerstand[5] = {
    { 0.0f, 0, 0 },
    { 18.5f, 0xDC, 1 },
    { 18.5f, 0xDC, 1 },
    { 1.75f, 0xDD, 2 },
    { 18.5f, 0xDC, 1 },
};

Struct_chburgerstand_Anim D_80800C10_chburgerstand[3] = {
    { 0.0f, 0, 0 },
    { 1.75f, 0xD9, 68 },
    { 1.75f, 0xD9, 2 },
};

ActorData D_80800C28_chburgerstand = {
    /*0x0*/ 0x1B7,
    /*0x2*/ 0x32B,
    /*0x4*/ 0x6AE,
    /*0x6*/ 1,
    /*0x8*/ D_80800BE8_chburgerstand,
    /*0xC*/ chburgerstand_actor32B_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x160,
    /*0x28*/ chburgerstand_actor32B_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chburgerstand_actor32B_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x6412,
    /*0x40*/ chburgerstand_actor32B_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800C70_chburgerstand = {
    /*0x0*/ 0x1B8,
    /*0x2*/ 0x32C,
    /*0x4*/ 0x6AF,
    /*0x6*/ 1,
    /*0x8*/ D_80800C10_chburgerstand,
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
    /*0x34*/ chburgerstand_actor32C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8010,
    /*0x3E*/ 0x2812,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800CB8_chburgerstand = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x32F,
    /*0x4*/ 0x774,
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
    /*0x34*/ chburgerstand_actor32F_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800D00_chburgerstand = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x330,
    /*0x4*/ 0x760,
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
    /*0x34*/ chburgerstand_actor330_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chburgerstand_actor330_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80800D48_chburgerstand[2] = { 0x001303FF, 0x00000000 };
f32 D_80800D50_chburgerstand[4] = { 235.0f, 170.0f, 100.0f, 110.0f };
u32 D_80800D60_chburgerstand[3] = { 0x00130430, 0x000D0099, 0x00B30000 };
u32 D_80800D6C_chburgerstand[4] = { 0x00130449, 0x000D00B3, 0x00CC0016, 0x2EE00000 };
u32 D_80800D7C_chburgerstand[3] = { 0x00130500, 0x000D00F3, 0x010C0000 };
u32 D_80800D88_chburgerstand[3] = { 0x00130502, 0x000D00C0, 0x00D90000 };
u32 D_80800D94_chburgerstand[3] = { 0x00130503, 0x000D00D9, 0x00F30000 };
u32 D_80800DA0_chburgerstand[3] = { 0x00130501, 0x000D00F3, 0x010C0000 };
u32 D_80800DAC_chburgerstand[3] = { 0x3F1EB852, 0x3F266666, 0xBF800000 };
u32 D_80800DB8_chburgerstand[5] = { 0x3F051EB8, 0x3F0CCCCD, 0x3F3851EC, 0x3F400000, 0xBF800000 };
u32 D_80800DCC_chburgerstand[4] = { 0x3E4CCCCD, 0x3E77CED9, 0x3E99999A, 0xBF800000 };
f32 D_80800DDC_chburgerstand[4] = { 0.12f, 0.62f, 0.65f, -1.0f };

s32 D_80800DEC_chburgerstand[10] = {
    0x0310001D, 0x09DD0016, 0x0208001F, 0x50C05000, 0x00220033, 0x004C00CC, 0x01000015, 0x00000099,
    0x002B0100, 0x01330000,
};

s32 D_80800E14_chburgerstand[5] = { 0x009D0000, 0x01900050, 0x00000006, 0x07320200, 0x00000000 };

ActorData* chburgerstand_actor32B_getActorData()
{
    return &D_80800C28_chburgerstand;
}

ActorData* chburgerstand_actor32C_getActorData()
{
    return &D_80800C70_chburgerstand;
}

ActorData* chburgerstand_actor32F_getActorData()
{
    return &D_80800CB8_chburgerstand;
}

ActorData* chburgerstand_actor330_getActorData()
{
    return &D_80800D00_chburgerstand;
}

void chburgerstand_actor32B_init(u8 *arg0)
{
  s32 temp_v0;
  if (_glcutDll_isSpecialCutsceneActive() != 0)
  {
    func_80102424(arg0, 4);
  }
  else
  {
    *((u8 *) (((s8 *) arg0) + 0x65)) = (u8) (((*((u8 *) (((s8 *) arg0) + 0x65))) & 0xFFFE) | ((flag_getValue(FLAG_09F_UNK) & 0xFFFF) & 1));
  }
  func_80103110(arg0, (*((u16 *) (((s8 *) arg0) + 0x64))) & 1);
  temp_v0 = _subaddiefind_findActorByPropId(0x32F, 0);
  if (temp_v0 != 0)
  {
    ml_vec3f_copy(arg0 + 0x18, temp_v0 + 4);
    *((f32 *) (((s8 *) arg0) + 0x1C)) = (f32) (*((f32 *) (((s8 *) arg0) + 8)));
  }
}

void chburgerstand_actor32B_update(Actor *this) {
    if (actor_getAdditionalMem(this, 1) != NULL) {
        _suexpression_update(actor_getAdditionalMem(this, 1), this->marker, 0);
        if (actor_getAnimIndex(this) != 0xDC || !actor_isAnimTimerInRange(this, 0.32f, 0.95f)) {
            _suexpression_setPlayerGazeSuppression(actor_getAdditionalMem(this, 1), 1);
        }
    }
    character_pushOutOfCylinder(character_getActiveIndex(), this->actorDataf, 300.0f, -10.0f, 260.0f);
    switch (this->unk70_10) {
    case 1:
        chburgerstand_playAnimationSounds(this);
        chburgerstand_spawnFoodParticles(this);
        chburgerstand_checkDialogue(this);
        break;
    case 2:
        chburgerstand_playAnimationSounds(this);
        chburgerstand_spawnFoodParticles(this);
        break;
    case 3:
        _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800D48_chburgerstand, 0.7f);
        if (actor_isAnimStopped(this)) {
            inventory_addValue(0x4B, 5 - inventory_getValue(0x4B));
            soundEffect_play(0xE);
            func_80102424(this, 1);
            actorMarker_mark_delete(this->unk3C);
            this->unk3C = NULL;
            _subaddiedialog_show(this->marker, 0x10FE, 6, this->position, 0x51);
        }
        break;
    case 4:
        chburgerstand_playAnimationSounds(this);
        chburgerstand_spawnFoodParticles(this);
        break;
    }
}

void chburgerstand_actor32B_free(Actor* arg0)
{
    chburgerstand_stopExpression(arg0);
}

s32 chburgerstand_actor32B_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    s32 result;

    switch (arg1) {
    default:
        return 0;
    case 0x2E:
        chburgerstand_handleDialogueEvent(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x2F:
        chburgerstand_movePlayerToStand(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        activePlayer_setControlStateAtPosition(2, this->position);
        break;
    case 0x3D:
        chburgerstand_spawnLinkedActor(this);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_80800D50_chburgerstand, this->scale);
        break;
    case 0xA:
        this->unk64_16 = TRUE;
        func_80102424(this, 2);
        actor_setAnimTimer(this, 0.0f);
        func_80103110(this, 1);
        if (this->unk3C != NULL) {
            actorList_getFromMarker(this->unk3C)->unk64_16 = this->unk64_16;
        }
        _capod_entrypoint_13(this->marker, NULL, 0x11, 0x30);
        _subaddiedialog_show(this->marker, 0x10DF, 4, this->position, 0x50);
        break;
    case 0x29:
        chburgerstand_startExpression(this);
        break;
    case 0x2A:
        chburgerstand_stopExpression(this);
        break;
    case 0x95:
        if (inventory_getValue(0x4B) == 0) {
            func_80108B04(this, 0);
        }
        break;
    case 0xB8:
        switch (arg2 & 0xFFFF) {
        default:
            return 0;
        case 1:
            result = this->unk3C ? 0x10AB : 0x10AC;
            return result;
        case 2:
            result = this->unk3C ? 0x1106 : 0x1107;
            return result;
        }
    }
    return 1;
}

void chburgerstand_playAnimationSounds(Actor *this) {
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800D7C_chburgerstand, 0.02f);
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800D88_chburgerstand, 0.04f);
    _subaddieaudioquick_playAtAnimTime(this, this->position, D_80800D94_chburgerstand, 0.11f);
    _subaddieaudioquick_playAtAnimTimes(this, this->position, D_80800D60_chburgerstand, D_80800DAC_chburgerstand);
    _subaddieaudioquick_playAtAnimTimes(this, this->position, D_80800D6C_chburgerstand, D_80800DB8_chburgerstand);
    _subaddieaudioquick_playAtAnimTimes(this, this->position, D_80800DA0_chburgerstand, D_80800DCC_chburgerstand);
}

void chburgerstand_spawnFoodParticles(Actor *this) {
    f32 sp34[3];
    s32 p;

    if (actor_findReachedAnimTime(this, D_80800DDC_chburgerstand) && _subaddieskeleton_getReferenceOrActorPosition(this->marker, 4, sp34)) {
        sp34[1] -= 30.0f;
        p = func_800BABB8(0, sp34, 0, this->scale, D_80800DEC_chburgerstand);
        particleEmitter_setSphericalVelocityRange(p, 0x2D, *(f32 *)((u8 *)this + 0x48) - 50.0f, this->scale * 10.0f, 0x3C, *(f32 *)((u8 *)this + 0x48) + 50.0f, this->scale * 20.0f);
        particleEmitter_emitN(p, 3);
    }
}

void chburgerstand_startExpression(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 1U) == NULL) {
        _suexpression_initActorData(arg0, 1, 0x50);
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0x42480000, 0x41A00000);
        _suexpression_setGazeRange(actor_getAdditionalMem(arg0, 1U), 0x3E8);
    }
}

void chburgerstand_stopExpression(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void chburgerstand_checkDialogue(Actor *this) {
    if (_subaddiedialog_tryStartDialogSet(this, this->position, (s32)D_80800E14_chburgerstand, (s32)D_80800BC0_chburgerstand, 5)) {
        activePlayer_setControlStateAtPosition(1, this->position);
    }
}

void chburgerstand_handleDialogueEvent(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x10DF:
        _capod_entrypoint_14();
        func_80102424(this, 1);
        break;
    case 0x10FE:
        activePlayer_setStateAndControl(0);
        func_80102424(this, 1);
        break;
    default:
        if (this->unk3C != 0 && _subaddiedialog_findDialogOption(this, arg1, (s32)D_80800BC0_chburgerstand, 5) == 2) {
            func_80102424(this, 3);
            func_80102424(actorList_getFromMarker(this->unk3C), 2);
        } else {
            func_80102424(this, 1);
            func_80090708(0);
        }
        break;
    }
}

void chburgerstand_movePlayerToStand(Actor *actor, s32 arg1, s32 arg2) {
    f32 target[3];
    f32 position[3];
    s32 pad307;

    if (actor->unk3C == 0 ) {
        return;
    }
    if (_subaddiedialog_findDialogOption(actor, arg1, (s32)D_80800BC0_chburgerstand, 5) != 2) {
        return;
    }
    player_getCachedCoords(position);
    ml_vec3f_copy(target, actor->position);
    ml_translateAngleDist(target, actor->rotation[1], 340.0f);
    if (50.0f < ml_vec3f_distance(position, target)) {
        func_80090708(0);
        activePlayer_resetDrone();
        activePlayer_setDroneCallback(func_8010D5DC, actor->marker);
        activePlayer_droneToPositionAtSpeed(target, 170.0f);
    }
}

void chburgerstand_spawnLinkedActor(Actor *this) {
    Actor *other;
    s32 fade[3];

    other = actor_spawnChild(0x32C, &this);
    actor_setScale(other, this->scale);
    _subaddiefade_getColor(this, fade);
    _subaddiefade_setColor(other, fade);
    this->unk3C = other->marker;
    other->unk64_16 = this->unk64_16;
}

void chburgerstand_actor32C_init(s32 arg0) 
{
}

void chburgerstand_actor32F_init(Actor *this) {
    s32 openFlag;

    if (map_getCurrent() == 0x124) {
        actor_disableMarkerCollision(this);
    }
    this->position[1] -= 225.0f;
    if (_glcutDll_isSpecialCutsceneActive()) {
        openFlag = -1;
        func_80101FDC(this, 4);
    } else {
        openFlag = 0x9F;
    }
    if (_chdoormake_openToOffset(this, 0.0f, 90.0f, 225.0f, 0x20, openFlag)) {
        _chdoormake_setMotionSpeed(this, 2.0f);
        _chdoormake_setMotionSpeed(this, 2.0f);
        _chdoormake_setPreset(this, 3);
    }
}

void chburgerstand_actor330_init(s32 arg0)
{
    _chswitch_initWithAnimation(arg0,FLAG_09F_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 chburgerstand_actor330_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 7:
            event_sendToActorsOfType(0x32F, 7, 0);
            event_sendToActorsOfType(0x32B, 0xA, 0);
            break;
        default:
            return _chswitch_actor33F_eventHandler(actor, event, arg2);
    }
    return 1;
}
